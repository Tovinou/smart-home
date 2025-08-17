#include "test_common.h"
#include "BME280_Sensor.h"

static BME280_Sensor bme280;

void test_bme280_sensor_driver() {
    print_test_header("BME280 Sensor Driver Test");
    
    // Test initialization
    bool init_result = bme280.init();
    TEST_ASSERT_TRUE_MESSAGE(init_result, "BME280 initialization failed");
    
    if (init_result) {
        // Test temperature reading
        float temperature;
        bool temp_result = bme280.readTemperature(&temperature);
        TEST_ASSERT_TRUE_MESSAGE(temp_result, "Temperature reading failed");
        TEST_ASSERT_FLOAT_WITHIN_MESSAGE(50.0f, temperature, 100.0f, "Temperature out of reasonable range");
        
        // Test humidity reading
        float humidity;
        bool hum_result = bme280.readHumidity(&humidity);
        TEST_ASSERT_TRUE_MESSAGE(hum_result, "Humidity reading failed");
        TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.0f, humidity, 100.0f, "Humidity out of valid range");
        
        // Test pressure reading
        float pressure;
        bool press_result = bme280.readPressure(&pressure);
        TEST_ASSERT_TRUE_MESSAGE(press_result, "Pressure reading failed");
        TEST_ASSERT_FLOAT_WITHIN_MESSAGE(300.0f, pressure, 1200.0f, "Pressure out of reasonable range");
        
        // Test combined reading
        float temp2, hum2, press2;
        bool combined_result = bme280.readAllData(&temp2, &hum2, &press2);
        TEST_ASSERT_TRUE_MESSAGE(combined_result, "Combined reading failed");
        
        // Test power management
        bme280.powerDown();
        delay(100);
        bme280.powerUp();
        delay(100);
        
        Serial.printf("BME280 Test Results - Temp: %.2f°C, Humidity: %.2f%%, Pressure: %.2f hPa\n", 
                     temperature, humidity, pressure);
    }
    
    print_test_result("BME280 Sensor Driver", init_result);
}
