#include "test_common.h"
#include "PowerManager.h"

static PowerManager powerManager;

void test_power_management() {
    print_test_header("Power Management Test");
    
    // Test initialization
    bool init_result = powerManager.init();
    TEST_ASSERT_TRUE_MESSAGE(init_result, "Power manager initialization failed");
    
    if (init_result) {
        // Test battery monitoring
        BatteryInfo battery = powerManager.getBatteryInfo();
        TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0.0f, battery.voltage, "Battery voltage should be non-negative");
        TEST_ASSERT_LESS_OR_EQUAL_MESSAGE(5.0f, battery.voltage, "Battery voltage seems too high");
        TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0.0f, battery.percentage, "Battery percentage should be non-negative");
        TEST_ASSERT_LESS_OR_EQUAL_MESSAGE(100.0f, battery.percentage, "Battery percentage should not exceed 100%");
        
        // Test power state management
        PowerState state = powerManager.getCurrentState();
        TEST_ASSERT_TRUE_MESSAGE(state >= POWER_STATE_ACTIVE && state <= POWER_STATE_DEEP_SLEEP, 
                                "Power state should be within valid range");
        
        // Test activity tracking
        powerManager.updateActivity();
        unsigned long idleTime = powerManager.getIdleTime();
        TEST_ASSERT_LESS_THAN_MESSAGE(1000, idleTime, "Idle time should be minimal after activity update");
        
        // Test sleep interval configuration
        uint32_t originalInterval = powerManager.getSleepInterval();
        powerManager.setSleepInterval(600); // 10 minutes
        TEST_ASSERT_EQUAL_MESSAGE(600, powerManager.getSleepInterval(), "Sleep interval not set correctly");
        powerManager.setSleepInterval(originalInterval); // Restore original
        
        // Test wake-up reason (will be WAKEUP_UNKNOWN in normal operation)
        WakeupReason reason = powerManager.getWakeupReason();
        TEST_ASSERT_TRUE_MESSAGE(reason >= WAKEUP_TIMER && reason <= WAKEUP_UNKNOWN, 
                                "Wake-up reason should be within valid range");
        
        // Test power status reporting
        String statusString = powerManager.getPowerStatusString();
        TEST_ASSERT_TRUE_MESSAGE(statusString.length() > 0, "Power status string should not be empty");
        
        Serial.printf("Power Management Test Results - Battery: %.2fV (%.1f%%), State: %d\n", 
                     battery.voltage, battery.percentage, state);
    }
    
    print_test_result("Power Management", init_result);
}
