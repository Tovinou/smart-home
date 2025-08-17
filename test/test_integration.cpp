#include "test_common.h"
#include "SensorManager.h"
#include "DataProcessor.h"
#include "ConnectivityManager.h"
#include "PowerManager.h"

static SensorManager sensorManager;
static DataProcessor dataProcessor;
static ConnectivityManager connectivity;
static PowerManager powerManager;

void test_integration_full_sensor_reading_cycle() {
    print_test_header("Integration Test - Full Sensor Reading Cycle");
    
    bool overall_success = true;
    
    // Initialize all components
    bool sensor_init = sensorManager.init();
    bool data_init = dataProcessor.init();
    bool power_init = powerManager.init();
    bool conn_init = connectivity.init("test_ssid", "test_password", 
                                      "test.broker.com", 1883, 
                                      "test_user", "test_pass", "test_device");
    
    overall_success &= sensor_init && data_init && power_init && conn_init;
    
    if (overall_success) {
        // Simulate full sensor reading cycle
        SensorData sensorData;
        bool read_success = sensorManager.readAllSensors(&sensorData);
        
        if (read_success) {
            // Process the data
            ProcessedData processedData;
            bool process_success = dataProcessor.processReading(&sensorData, &processedData);
            TEST_ASSERT_TRUE_MESSAGE(process_success, "Data processing failed in integration test");
            
            if (process_success) {
                // Store the data
                bool store_success = dataProcessor.storeReading(&processedData);
                TEST_ASSERT_TRUE_MESSAGE(store_success, "Data storage failed in integration test");
                
                // Check power status
                powerManager.updateActivity();
                BatteryInfo battery = powerManager.getBatteryInfo();
                TEST_ASSERT_TRUE_MESSAGE(battery.voltage > 0, "Battery monitoring failed in integration test");
                
                // Test connectivity interface (will fail without network)
                connectivity.publishSensorData(processedData);
                
                Serial.printf("Integration Test Results - Temp: %.2f°C, Humidity: %.2f%%, Pressure: %.2f hPa, Light: %.2f lux, Battery: %.2fV\n",
                             processedData.filtered_temperature, processedData.filtered_humidity,
                             processedData.filtered_pressure, processedData.filtered_light, battery.voltage);
            }
        } else {
            Serial.println("Sensor reading failed - using mock data for integration test");
            // Use mock data for testing when sensors are not available
            sensorData = {
                .temperature = 25.5f,
                .humidity = 45.0f,
                .pressure = 1013.25f,
                .lightIntensity = 500.0f,
                .timestamp = millis(),
                .valid = true
            };
            
            ProcessedData processedData;
            bool process_success = dataProcessor.processReading(&sensorData, &processedData);
            TEST_ASSERT_TRUE_MESSAGE(process_success, "Mock data processing failed");
        }
    }
    
    // Cleanup
    dataProcessor.deinit();
    
    print_test_result("Integration Test", overall_success);
}
