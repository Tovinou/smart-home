#include <Arduino.h>
#include <unity.h>
#include <Wire.h>
#include "test_common.h"

// Test logging tag
const char *TEST_TAG = "ENV_MONITOR_TEST";

// Mock data for testing
TestEnvData mock_data = {
    .temperature = 25.5f,
    .humidity = 45.0f,
    .pressure = 1013.25f,
    .light = 500.0f,
    .battery = 85
};

// Test function declarations
void test_bme280_sensor_driver();
void test_bh1750_light_sensor_driver();
void test_data_processing();
void test_connectivity();
void test_power_management();
void test_integration_full_sensor_reading_cycle();

void setup() {
    Serial.begin(115200);
    delay(2000); // Wait for serial monitor
    
    Wire.begin(CONFIG_I2C_SDA_PIN, CONFIG_I2C_SCL_PIN);
    Wire.setClock(CONFIG_I2C_CLOCK_SPEED);
    
    // Initialize Unity test framework
    UNITY_BEGIN();
    
    Serial.println("Starting Smart Environment Monitor tests...");
    
    // Run all tests
    RUN_TEST(test_bme280_sensor_driver);
    RUN_TEST(test_bh1750_light_sensor_driver);
    RUN_TEST(test_data_processing);
    RUN_TEST(test_connectivity);
    RUN_TEST(test_power_management);
    RUN_TEST(test_integration_full_sensor_reading_cycle);
    
    // Report results
    UNITY_END();
    
    Serial.println("All tests completed.");
}

void loop() {
    // Tests run once in setup()
    delay(1000);
}
