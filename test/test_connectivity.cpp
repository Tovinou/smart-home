#include "test_common.h"
#include "ConnectivityManager.h"

static ConnectivityManager connectivity;

void test_connectivity() {
    print_test_header("Connectivity Test");
    
    // Test initialization (without actual WiFi credentials for unit test)
    bool init_result = connectivity.init("test_ssid", "test_password", 
                                        "test.broker.com", 1883, 
                                        "test_user", "test_pass", "test_device");
    TEST_ASSERT_TRUE_MESSAGE(init_result, "Connectivity manager initialization failed");
    
    if (init_result) {
        // Test connection status (will fail without real credentials, but tests the interface)
        String status = connectivity.getConnectionStatus();
        TEST_ASSERT_TRUE_MESSAGE(status.length() > 0, "Connection status should not be empty");
        
        // Test MQTT message formatting (without actual publishing)
        ProcessedData testData = {
            .filtered_temperature = 25.5f,
            .filtered_humidity = 45.0f,
            .filtered_pressure = 1013.25f,
            .filtered_light = 500.0f,
            .timestamp = millis(),
            .quality = DATA_QUALITY_GOOD,
            .threshold_violated = false
        };
        
        // These will fail without network connection, but test the interface
        Serial.println("Testing MQTT interface (will fail without network):");
        connectivity.publishSensorData(testData);
        connectivity.publishHeartbeat();
        connectivity.publishDeviceStatus();
        
        Serial.printf("Connectivity Test Results - Status: %s\n", status.c_str());
    }
    
    print_test_result("Connectivity", init_result);
}
