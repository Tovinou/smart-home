#include "PowerManager.h"

PowerManager::PowerManager() : adcChars(nullptr), sleepIntervalSeconds(DEFAULT_SLEEP_INTERVAL_SEC),
                              lastActivityTime(0), currentState(POWER_STATE_ACTIVE), sensorCallback(nullptr) {
}

PowerManager::~PowerManager() {
    deinit();
}

bool PowerManager::init() {
    Serial.println("Initializing Power Manager");
    
    // Initialize ADC for battery monitoring
    initializeADC();
    
    // Configure wake-up sources
    configureWakeupSources();
    
    // Update activity timestamp
    lastActivityTime = millis();
    currentState = POWER_STATE_ACTIVE;
    
    // Handle wake-up if coming from deep sleep
    handleWakeup();
    
    Serial.println("Power Manager initialized successfully");
    return true;
}

void PowerManager::deinit() {
    if (adcChars) {
        free(adcChars);
        adcChars = nullptr;
    }
}

BatteryInfo PowerManager::getBatteryInfo() {
    BatteryInfo info;
    info.voltage = getBatteryVoltage();
    info.percentage = calculateBatteryPercentage(info.voltage);
    info.isLow = info.voltage < LOW_BATTERY_THRESHOLD;
    info.isCritical = info.voltage < CRITICAL_BATTERY_THRESHOLD;
    
    return info;
}

float PowerManager::getBatteryVoltage() {
    uint32_t adcReading = 0;
    
    // Multisampling for better accuracy
    for (int i = 0; i < NO_OF_SAMPLES; i++) {
        adcReading += adc1_get_raw(BATTERY_ADC_CHANNEL);
    }
    adcReading /= NO_OF_SAMPLES;
    
    // Convert ADC reading to voltage
    uint32_t voltageMv = esp_adc_cal_raw_to_voltage(adcReading, adcChars);
    
    // Account for voltage divider (if used)
    float batteryVoltage = (voltageMv * VOLTAGE_DIVIDER_RATIO) / 1000.0;
    
    return batteryVoltage;
}

float PowerManager::getBatteryPercentage() {
    float voltage = getBatteryVoltage();
    return calculateBatteryPercentage(voltage);
}

bool PowerManager::isLowBattery() {
    return getBatteryVoltage() < LOW_BATTERY_THRESHOLD;
}

bool PowerManager::isCriticalBattery() {
    return getBatteryVoltage() < CRITICAL_BATTERY_THRESHOLD;
}

PowerState PowerManager::getCurrentState() {
    return currentState;
}

bool PowerManager::shouldEnterDeepSleep() {
    unsigned long currentTime = millis();
    unsigned long idleTime = currentTime - lastActivityTime;
    
    // Check if idle time exceeds threshold
    if (idleTime > (IDLE_TIMEOUT_SEC * 1000)) {
        currentState = POWER_STATE_IDLE;
        return true;
    }
    
    // Check battery level
    if (isLowBattery()) {
        Serial.printf("Low battery detected: %.2fV\n", getBatteryVoltage());
        currentState = POWER_STATE_LOW_BATTERY;
        return true;
    }
    
    // Check critical battery level
    if (isCriticalBattery()) {
        Serial.printf("Critical battery detected: %.2fV\n", getBatteryVoltage());
        currentState = POWER_STATE_LOW_BATTERY;
        return true;
    }
    
    return false;
}

void PowerManager::enterDeepSleep() {
    Serial.printf("Entering deep sleep for %d seconds\n", sleepIntervalSeconds);
    
    // Power down sensors
    powerDownSensors();
    
    // Configure wake-up timer
    esp_sleep_enable_timer_wakeup(sleepIntervalSeconds * 1000000ULL);
    
    // Update state
    currentState = POWER_STATE_DEEP_SLEEP;
    
    // Enter deep sleep
    esp_deep_sleep_start();
}

void PowerManager::enterLightSleep(uint32_t durationMs) {
    Serial.printf("Entering light sleep for %d ms\n", durationMs);
    
    // Configure wake-up timer for light sleep
    esp_sleep_enable_timer_wakeup(durationMs * 1000ULL);
    
    // Enter light sleep
    esp_light_sleep_start();
    
    Serial.println("Woke up from light sleep");
}

void PowerManager::updateActivity() {
    lastActivityTime = millis();
    if (currentState != POWER_STATE_ACTIVE) {
        currentState = POWER_STATE_ACTIVE;
        Serial.println("Power state: ACTIVE");
    }
}

unsigned long PowerManager::getIdleTime() {
    return millis() - lastActivityTime;
}

void PowerManager::setSleepInterval(uint32_t intervalSeconds) {
    sleepIntervalSeconds = intervalSeconds;
    Serial.printf("Sleep interval updated to %d seconds\n", sleepIntervalSeconds);
}

uint32_t PowerManager::getSleepInterval() {
    return sleepIntervalSeconds;
}

void PowerManager::configureWakeupSources() {
    // Configure timer wake-up
    esp_sleep_enable_timer_wakeup(sleepIntervalSeconds * 1000000ULL);
    
    // Configure GPIO wake-up (boot button)
    esp_sleep_enable_ext0_wakeup(WAKE_UP_PIN, 0);
    
    Serial.println("Wake-up sources configured");
}

WakeupReason PowerManager::getWakeupReason() {
    esp_sleep_wakeup_cause_t wakeupReason = esp_sleep_get_wakeup_cause();
    
    switch (wakeupReason) {
        case ESP_SLEEP_WAKEUP_TIMER:
            return WAKEUP_TIMER;
        case ESP_SLEEP_WAKEUP_EXT0:
        case ESP_SLEEP_WAKEUP_EXT1:
            return WAKEUP_EXTERNAL;
        case ESP_SLEEP_WAKEUP_TOUCHPAD:
            return WAKEUP_TOUCHPAD;
        case ESP_SLEEP_WAKEUP_ULP:
            return WAKEUP_ULP;
        default:
            return WAKEUP_UNKNOWN;
    }
}

void PowerManager::handleWakeup() {
    WakeupReason reason = getWakeupReason();
    
    switch (reason) {
        case WAKEUP_TIMER:
            Serial.println("Wakeup caused by timer");
            break;
        case WAKEUP_EXTERNAL:
            Serial.println("Wakeup caused by external signal");
            break;
        case WAKEUP_TOUCHPAD:
            Serial.println("Wakeup caused by touchpad");
            break;
        case WAKEUP_ULP:
            Serial.println("Wakeup caused by ULP program");
            break;
        default:
            Serial.println("Wakeup was not caused by deep sleep");
            break;
    }
    
    // Power up sensors after wake-up
    powerUpSensors();
    
    // Update activity timestamp
    updateActivity();
}

void PowerManager::setSensorPowerCallback(SensorPowerCallback callback) {
    sensorCallback = callback;
}

void PowerManager::powerDownSensors() {
    if (sensorCallback) {
        sensorCallback(false);
        Serial.println("Sensors powered down via callback");
    } else {
        Serial.println("No sensor power callback set");
    }
}

void PowerManager::powerUpSensors() {
    if (sensorCallback) {
        sensorCallback(true);
        Serial.println("Sensors powered up via callback");
    } else {
        Serial.println("No sensor power callback set");
    }
}

void PowerManager::printPowerStatus() {
    BatteryInfo battery = getBatteryInfo();
    
    Serial.println("=== Power Status ===");
    Serial.printf("Battery Voltage: %.2fV\n", battery.voltage);
    Serial.printf("Battery Percentage: %.1f%%\n", battery.percentage);
    Serial.printf("Battery Status: %s\n", battery.isCritical ? "CRITICAL" : 
                                         battery.isLow ? "LOW" : "GOOD");
    Serial.printf("Power State: %d\n", currentState);
    Serial.printf("Idle Time: %lu ms\n", getIdleTime());
    Serial.printf("Sleep Interval: %d seconds\n", sleepIntervalSeconds);
    Serial.println("==================");
}

String PowerManager::getPowerStatusString() {
    BatteryInfo battery = getBatteryInfo();
    String status = "Battery: " + String(battery.voltage, 2) + "V (" + 
                   String(battery.percentage, 1) + "%), State: " + String(currentState);
    return status;
}

// Private methods
void PowerManager::initializeADC() {
    // Configure ADC
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(BATTERY_ADC_CHANNEL, ADC_ATTEN_DB_11);
    
    // Characterize ADC
    adcChars = (esp_adc_cal_characteristics_t*)calloc(1, sizeof(esp_adc_cal_characteristics_t));
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_12, 1100, adcChars);
    
    Serial.println("ADC initialized for battery monitoring");
}

float PowerManager::calculateBatteryPercentage(float voltage) {
    // Simple linear approximation for Li-ion battery
    // Adjust these values based on your specific battery characteristics
    const float minVoltage = 3.0;  // 0% charge
    const float maxVoltage = 4.2;  // 100% charge
    
    if (voltage <= minVoltage) return 0.0;
    if (voltage >= maxVoltage) return 100.0;
    
    return ((voltage - minVoltage) / (maxVoltage - minVoltage)) * 100.0;
}
