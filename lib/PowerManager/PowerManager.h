#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <Arduino.h>
#include <esp_sleep.h>
#include <esp_adc_cal.h>
#include <driver/adc.h>

#define DEFAULT_SLEEP_INTERVAL_SEC 300  // 5 minutes
#define IDLE_TIMEOUT_SEC 60            // 1 minute
#define LOW_BATTERY_THRESHOLD 3.3      // Volts
#define CRITICAL_BATTERY_THRESHOLD 3.0 // Volts
#define BATTERY_ADC_CHANNEL ADC1_CHANNEL_0  // GPIO36
#define VOLTAGE_DIVIDER_RATIO 2.0      // Adjust based on your voltage divider
#define NO_OF_SAMPLES 64               // Multisampling for accuracy
#define WAKE_UP_PIN GPIO_NUM_0         // Boot button for external wake-up

enum PowerState {
    POWER_STATE_ACTIVE = 0,
    POWER_STATE_IDLE = 1,
    POWER_STATE_LOW_BATTERY = 2,
    POWER_STATE_DEEP_SLEEP = 3
};

enum WakeupReason {
    WAKEUP_TIMER = 0,
    WAKEUP_EXTERNAL = 1,
    WAKEUP_TOUCHPAD = 2,
    WAKEUP_ULP = 3,
    WAKEUP_UNKNOWN = 4
};

struct BatteryInfo {
    float voltage;
    float percentage;
    bool isLow;
    bool isCritical;
};

class PowerManager {
private:
    esp_adc_cal_characteristics_t* adcChars;
    uint32_t sleepIntervalSeconds;
    unsigned long lastActivityTime;
    PowerState currentState;
    
    // Sensor power control callback
    typedef void (*SensorPowerCallback)(bool powerOn);
    SensorPowerCallback sensorCallback;
    
    // Private methods
    void initializeADC();
    float calculateBatteryPercentage(float voltage);
    
public:
    PowerManager();
    ~PowerManager();
    
    bool init();
    void deinit();
    
    // Battery monitoring
    BatteryInfo getBatteryInfo();
    float getBatteryVoltage();
    float getBatteryPercentage();
    bool isLowBattery();
    bool isCriticalBattery();
    
    // Power state management
    PowerState getCurrentState();
    bool shouldEnterDeepSleep();
    void enterDeepSleep();
    void enterLightSleep(uint32_t durationMs);
    
    // Activity tracking
    void updateActivity();
    unsigned long getIdleTime();
    
    // Sleep configuration
    void setSleepInterval(uint32_t intervalSeconds);
    uint32_t getSleepInterval();
    void configureWakeupSources();
    
    // Wake-up handling
    WakeupReason getWakeupReason();
    void handleWakeup();
    
    // Sensor power control
    void setSensorPowerCallback(SensorPowerCallback callback);
    void powerDownSensors();
    void powerUpSensors();
    
    // Utility methods
    void printPowerStatus();
    String getPowerStatusString();
};

#endif
