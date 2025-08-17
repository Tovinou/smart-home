#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include "config.h"
#include "SensorManager.h"
#include "DataProcessor.h"
#include "ConnectivityManager.h"
#include "PowerManager.h"

// Global objects
SensorManager sensorManager;
DataProcessor dataProcessor;
ConnectivityManager connectivity;
PowerManager powerManager;

// Task handles
TaskHandle_t sensorTaskHandle = NULL;
TaskHandle_t connectivityTaskHandle = NULL;
TaskHandle_t powerTaskHandle = NULL;

// Function declarations
void sensorTask(void* parameter);
void connectivityTask(void* parameter);
void powerTask(void* parameter);
void handleCloudCommand(const String& command, DynamicJsonDocument& params);
void sensorPowerControl(bool powerOn);

void setup() {
    Serial.begin(115200);
    delay(2000); // Wait for serial monitor
    
    Serial.println("========================================");
    Serial.println("Smart Environment Monitor Starting...");
    Serial.println("========================================");
    
    // Initialize I2C
    Wire.begin(CONFIG_I2C_SDA_PIN, CONFIG_I2C_SCL_PIN);
    Wire.setClock(CONFIG_I2C_CLOCK_SPEED);
    
    // Initialize GPIO
    pinMode(STATUS_LED_PIN, OUTPUT);
    pinMode(ALERT_LED_PIN, OUTPUT);
    digitalWrite(STATUS_LED_PIN, HIGH); // Indicate startup
    
    // Initialize components
    Serial.println("Initializing components...");
    
    bool init_success = true;
    
    // Initialize sensor manager
    if (!sensorManager.init()) {
        Serial.println("ERROR: Sensor Manager initialization failed!");
        init_success = false;
    }
    
    // Initialize data processor
    if (!dataProcessor.init()) {
        Serial.println("ERROR: Data Processor initialization failed!");
        init_success = false;
    }
    
    // Initialize power manager
    if (!powerManager.init()) {
        Serial.println("ERROR: Power Manager initialization failed!");
        init_success = false;
    }
    
    // Set sensor power control callback
    powerManager.setSensorPowerCallback(sensorPowerControl);
    
    // Initialize connectivity
    if (!connectivity.init(WIFI_SSID, WIFI_PASSWORD, 
                          MQTT_BROKER, MQTT_PORT, 
                          MQTT_USERNAME, MQTT_PASSWORD, DEVICE_ID)) {
        Serial.println("ERROR: Connectivity Manager initialization failed!");
        init_success = false;
    }
    
    // Set command callback
    connectivity.setCommandCallback(handleCloudCommand);
    
    if (!init_success) {
        Serial.println("CRITICAL: System initialization failed!");
        digitalWrite(ALERT_LED_PIN, HIGH);
        while (true) {
            delay(1000); // Halt system
        }
    }
    
    // Create FreeRTOS tasks
    xTaskCreatePinnedToCore(sensorTask, "SensorTask", 4096, NULL, 2, &sensorTaskHandle, 1);
    xTaskCreatePinnedToCore(connectivityTask, "ConnectivityTask", 4096, NULL, 1, &connectivityTaskHandle, 0);
    xTaskCreatePinnedToCore(powerTask, "PowerTask", 2048, NULL, 1, &powerTaskHandle, 0);
    
    digitalWrite(STATUS_LED_PIN, LOW); // Startup complete
    Serial.println("System initialized successfully!");
    Serial.println("========================================");
}

void loop() {
    // Main loop is handled by FreeRTOS tasks
    vTaskDelay(pdMS_TO_TICKS(1000));
}

void sensorTask(void* parameter) {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    
    while (true) {
        digitalWrite(STATUS_LED_PIN, HIGH); // Indicate sensor reading
        
        // Read sensor data
        SensorData sensorData;
        if (sensorManager.readAllSensors(&sensorData)) {
            // Process data
            ProcessedData processedData;
            if (dataProcessor.processReading(&sensorData, &processedData)) {
                // Store processed data
                dataProcessor.storeReading(&processedData);
                
                // Check for alerts
                if (processedData.threshold_violated) {
                    digitalWrite(ALERT_LED_PIN, HIGH);
                    // Alert will be sent by connectivity task
                } else {
                    digitalWrite(ALERT_LED_PIN, LOW);
                }
                
                // Update power manager activity
                powerManager.updateActivity();
                
                #if DEBUG_SENSOR_READINGS
                Serial.printf("Sensor Reading - T:%.2f°C H:%.2f%% P:%.2fhPa L:%.2flux Q:%d\n",
                             processedData.filtered_temperature, processedData.filtered_humidity,
                             processedData.filtered_pressure, processedData.filtered_light,
                             processedData.quality);
                #endif
            }
        } else {
            Serial.println("Sensor reading failed!");
        }
        
        digitalWrite(STATUS_LED_PIN, LOW);
        
        // Wait for next measurement cycle
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(MEASUREMENT_INTERVAL_MS));
    }
}

void connectivityTask(void* parameter) {
    unsigned long lastHeartbeat = 0;
    
    while (true) {
        // Maintain connectivity
        connectivity.loop();
        
        // Check if we have new data to send
        ProcessedData latestData;
        if (dataProcessor.getLatestReading(&latestData)) {
            if (connectivity.isConnected()) {
                // Send sensor data
                connectivity.publishSensorData(latestData);
                
                // Send alert if threshold violated
                if (latestData.threshold_violated) {
                    connectivity.publishAlert(latestData);
                }
            }
        }
        
        // Send periodic heartbeat
        unsigned long now = millis();
        if (now - lastHeartbeat > MQTT_HEARTBEAT_INTERVAL_MS) {
            if (connectivity.isConnected()) {
                connectivity.publishHeartbeat();
            }
            lastHeartbeat = now;
        }
        
        vTaskDelay(pdMS_TO_TICKS(CONNECTIVITY_CHECK_INTERVAL_MS));
    }
}

void powerTask(void* parameter) {
    while (true) {
        // Monitor battery and power status
        BatteryInfo battery = powerManager.getBatteryInfo();
        
        #if DEBUG_POWER_STATUS
        if (millis() % 60000 < 1000) { // Print every minute
            Serial.printf("Power Status - Battery: %.2fV (%.1f%%), State: %d\n",
                         battery.voltage, battery.percentage, powerManager.getCurrentState());
        }
        #endif
        
        // Check if we should enter deep sleep
        if (powerManager.shouldEnterDeepSleep()) {
            Serial.println("Entering deep sleep mode...");
            
            // Clean shutdown
            connectivity.disconnect();
            sensorManager.powerDownSensors();
            dataProcessor.deinit();
            
            // Enter deep sleep
            powerManager.enterDeepSleep();
        }
        
        vTaskDelay(pdMS_TO_TICKS(POWER_CHECK_INTERVAL_MS));
    }
}

void handleCloudCommand(const String& command, DynamicJsonDocument& params) {
    Serial.printf("Received cloud command: %s\n", command.c_str());
    
    if (command == "set_sleep_interval") {
        if (params.containsKey("interval")) {
            uint32_t interval = params["interval"];
            powerManager.setSleepInterval(interval);
            Serial.printf("Sleep interval set to %d seconds\n", interval);
        }
    } else if (command == "get_statistics") {
        DataStatistics stats;
        if (dataProcessor.getStatistics(&stats)) {
            // Send statistics via MQTT (implementation depends on requirements)
            Serial.printf("Statistics - Samples: %lu, Avg Temp: %.2f°C\n", 
                         stats.sample_count, stats.avg_temp);
        }
    } else if (command == "set_thresholds") {
        ThresholdConfig thresholds;
        if (dataProcessor.getThresholds(&thresholds)) {
            if (params.containsKey("temp_max")) thresholds.temp_max = params["temp_max"];
            if (params.containsKey("temp_min")) thresholds.temp_min = params["temp_min"];
            if (params.containsKey("humidity_max")) thresholds.humidity_max = params["humidity_max"];
            if (params.containsKey("humidity_min")) thresholds.humidity_min = params["humidity_min"];
            
            dataProcessor.setThresholds(&thresholds);
            Serial.println("Thresholds updated");
        }
    } else if (command == "export_data") {
        String csvData;
        if (dataProcessor.exportData(csvData)) {
            // Send data via MQTT or store for retrieval
            Serial.println("Data export completed");
        }
    } else {
        Serial.printf("Unknown command: %s\n", command.c_str());
    }
}

void sensorPowerControl(bool powerOn) {
    if (powerOn) {
        sensorManager.powerUpSensors();
    } else {
        sensorManager.powerDownSensors();
    }
}
