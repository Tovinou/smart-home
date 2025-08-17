#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include <Arduino.h>
#include <unity.h>
#include <Wire.h>
#include "config.h"
#include "SensorManager.h"
#include "DataProcessor.h"
#include "ConnectivityManager.h"
#include "PowerManager.h"

// Test logging tag
extern const char *TEST_TAG;

typedef struct {
    float temperature;
    float humidity;
    float pressure;
    float light;
    uint8_t battery;
} TestEnvData;

// Mock data for testing
extern TestEnvData mock_data;

void test_bme280_sensor_driver();
void test_bh1750_light_sensor_driver();
void test_data_processing();
void test_connectivity();
void test_power_management();
void test_integration_full_sensor_reading_cycle();

// Utility functions for testing
void print_test_header(const char* test_name);
void print_test_result(const char* test_name, bool passed);
bool compare_floats(float a, float b, float tolerance = 0.01f);

// Mock functions
void mock_sensor_init();
void mock_sensor_cleanup();
TestEnvData generate_mock_sensor_data();

#endif // TEST_COMMON_H
