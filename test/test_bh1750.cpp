#include "test_common.h"
#include "BH1750_Sensor.h"

static BH1750_Sensor bh1750;

void test_bh1750_light_sensor_driver() {
    print_test_header("BH1750 Light Sensor Driver Test");
    
    // Test initialization
    bool init_result = bh1750.init();
    TEST_ASSERT_TRUE_MESSAGE(init_result, "BH1750 initialization failed");
    
    if (init_result) {
        // Test light reading
        float lightIntensity;
        bool light_result = bh1750.readLight(&lightIntensity);
        TEST_ASSERT_TRUE_MESSAGE(light_result, "Light reading failed");
        TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0.0f, lightIntensity, "Light intensity should be non-negative");
        TEST_ASSERT_LESS_THAN_MESSAGE(200000.0f, lightIntensity, "Light intensity seems unreasonably high");
        
        // Test different measurement modes
        bool mode_result = bh1750.setMode(0x10); // High resolution mode
        TEST_ASSERT_TRUE_MESSAGE(mode_result, "Failed to set measurement mode");
        
        delay(200); // Wait for measurement
        
        float lightIntensity2;
        bool light_result2 = bh1750.readLight(&lightIntensity2);
        TEST_ASSERT_TRUE_MESSAGE(light_result2, "Second light reading failed");
        
        // Test power management
        bh1750.powerDown();
        delay(100);
        bh1750.powerUp();
        delay(200);
        
        Serial.printf("BH1750 Test Results - Light: %.2f lux\n", lightIntensity);
    }
    
    print_test_result("BH1750 Light Sensor Driver", init_result);
}
