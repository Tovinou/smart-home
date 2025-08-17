#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// WiFi Configuration
#define WIFI_SSID               "YOUR_WIFI_SSID"
#define WIFI_PASSWORD           "YOUR_WIFI_PASSWORD"

// MQTT Configuration
#define MQTT_BROKER             "your-mqtt-broker.com"
#define MQTT_PORT               1883
#define MQTT_USERNAME           "your_username"
#define MQTT_PASSWORD           "your_password"
#define DEVICE_ID               "smart_env_monitor_001"

// MQTT Topics
#define MQTT_TELEMETRY_TOPIC    "devices/" DEVICE_ID "/telemetry"
#define MQTT_ALERT_TOPIC        "devices/" DEVICE_ID "/alerts"
#define MQTT_HEARTBEAT_TOPIC    "devices/" DEVICE_ID "/heartbeat"
#define MQTT_STATUS_TOPIC       "devices/" DEVICE_ID "/status"
#define MQTT_COMMAND_TOPIC      "devices/" DEVICE_ID "/commands"

// I2C Configuration
#define CONFIG_I2C_SDA_PIN      21
#define CONFIG_I2C_SCL_PIN      22
#define CONFIG_I2C_CLOCK_SPEED  100000

// GPIO Configuration
#define STATUS_LED_PIN          2
#define ALERT_LED_PIN           4
#define WAKE_UP_PIN             GPIO_NUM_0

// Sensor I2C Addresses
#define BME280_ADDR             0x76
#define BH1750_ADDR             0x23

// BME280 Registers
#define BME280_REG_TEMP_MSB     0xFA
#define BME280_REG_HUM_MSB      0xFD
#define BME280_REG_PRESS_MSB    0xF7
#define BME280_REG_CTRL_HUM     0xF2
#define BME280_REG_CTRL_MEAS    0xF4
#define BME280_REG_CONFIG       0xF5

// BH1750 Commands
#define BH1750_POWER_DOWN       0x00
#define BH1750_POWER_ON         0x01
#define BH1750_RESET            0x07
#define BH1750_CONTINUOUS_HIGH_RES  0x10

// Sensor Thresholds
#define TEMP_THRESHOLD_HIGH     35.0f   // °C
#define TEMP_THRESHOLD_LOW      5.0f    // °C
#define HUMIDITY_THRESHOLD_HIGH 80.0f   // %
#define HUMIDITY_THRESHOLD_LOW  20.0f   // %
#define PRESSURE_THRESHOLD_HIGH 1100.0f // hPa
#define PRESSURE_THRESHOLD_LOW  900.0f  // hPa
#define LIGHT_THRESHOLD_HIGH    50000.0f // lux
#define LIGHT_THRESHOLD_LOW     10.0f   // lux

// Timing Configuration
#define MEASUREMENT_INTERVAL_MS     30000   // 30 seconds
#define MQTT_HEARTBEAT_INTERVAL_MS  300000  // 5 minutes
#define POWER_CHECK_INTERVAL_MS     60000   // 1 minute
#define CONNECTIVITY_CHECK_INTERVAL_MS 10000 // 10 seconds

// Power Management
#define DEFAULT_SLEEP_INTERVAL_SEC  300     // 5 minutes
#define IDLE_TIMEOUT_SEC           1800     // 30 minutes
#define LOW_BATTERY_THRESHOLD      3.3f     // Volts
#define CRITICAL_BATTERY_THRESHOLD 3.0f     // Volts
#define BATTERY_ADC_CHANNEL        ADC1_CHANNEL_0
#define VOLTAGE_DIVIDER_RATIO      2.0f
#define NO_OF_SAMPLES              64

// Data Processing
#define MAX_STORED_READINGS        100
#define DATA_VALIDATION_WINDOW     5

// Cloud Platform Selection (uncomment one)
// #define USE_AWS_IOT
// #define USE_GOOGLE_CLOUD_IOT
// #define USE_AZURE_IOT
#define USE_GENERIC_MQTT

#ifdef USE_AWS_IOT
    #undef MQTT_BROKER
    #undef MQTT_PORT
    #define MQTT_BROKER "your-endpoint.iot.region.amazonaws.com"
    #define MQTT_PORT   8883
#elif defined(USE_GOOGLE_CLOUD_IOT)
    #undef MQTT_BROKER
    #undef MQTT_PORT
    #define MQTT_BROKER "mqtt.googleapis.com"
    #define MQTT_PORT   8883
#elif defined(USE_AZURE_IOT)
    #undef MQTT_BROKER
    #undef MQTT_PORT
    #define MQTT_BROKER "your-hub.azure-devices.net"
    #define MQTT_PORT   8883
#endif

// Debug Configuration
#define DEBUG_SERIAL_ENABLED    1
#define DEBUG_SENSOR_READINGS   1
#define DEBUG_MQTT_MESSAGES     1
#define DEBUG_POWER_STATUS      1

#if DEBUG_SERIAL_ENABLED
    #define DEBUG_PRINT(x)      Serial.print(x)
    #define DEBUG_PRINTLN(x)    Serial.println(x)
    #define DEBUG_PRINTF(...)   Serial.printf(__VA_ARGS__)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
    #define DEBUG_PRINTF(...)
#endif

#endif // CONFIG_H
