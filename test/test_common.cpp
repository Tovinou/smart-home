#include "test_common.h"

void print_test_header(const char* test_name) {
    Serial.println("========================================");
    Serial.printf("Running Test: %s\n", test_name);
    Serial.println("========================================");
}

void print_test_result(const char* test_name, bool passed) {
    Serial.println("----------------------------------------");
    Serial.printf("Test: %s - %s\n", test_name, passed ? "PASSED" : "FAILED");
    Serial.println("----------------------------------------");
}

bool compare_floats(float a, float b, float tolerance) {
    return abs(a - b) <= tolerance;
}

void mock_sensor_init() {
    Serial.println("Mock sensor initialization");
}

void mock_sensor_cleanup() {
    Serial.println("Mock sensor cleanup");
}

TestEnvData generate_mock_sensor_data() {
    TestEnvData data;
    data.temperature = 20.0f + (random(0, 200) / 10.0f); // 20-40°C
    data.humidity = 30.0f + (random(0, 400) / 10.0f);    // 30-70%
    data.pressure = 1000.0f + (random(0, 200) / 10.0f);  // 1000-1020 hPa
    data.light = random(0, 10000) / 10.0f;               // 0-1000 lux
    data.battery = random(20, 100);                      // 20-100%
    return data;
}
