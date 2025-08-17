#include "SensorManager.h"

SensorManager::SensorManager() : initialized(false) {
}

bool SensorManager::init() {
    Serial.println("Initializing Sensor Manager");
    
    bool bme280_ok = bme280.init();
    bool bh1750_ok = bh1750.init();
    
    if (!bme280_ok || !bh1750_ok) {
        Serial.println("Failed to initialize one or more sensors");
        return false;
    }
    
    initialized = true;
    Serial.println("Sensor Manager initialized successfully");
    return true;
}

bool SensorManager::readAllSensors(SensorData* data) {
    if (!initialized) {
        Serial.println("Sensor Manager not initialized");
        return false;
    }
    
    data->timestamp = millis();
    data->valid = false;
    
    // Read environmental data from BME280
    bool bme_success = bme280.readAllData(&data->temperature, &data->humidity, &data->pressure);
    
    // Read light intensity from BH1750
    bool bh_success = bh1750.readLight(&data->lightIntensity);
    
    if (bme_success && bh_success) {
        data->valid = true;
        Serial.printf("Sensor readings - Temp: %.2f°C, Humidity: %.2f%%, Pressure: %.2f hPa, Light: %.2f lux\n",
                     data->temperature, data->humidity, data->pressure, data->lightIntensity);
        return true;
    } else {
        Serial.println("Failed to read sensor data");
        return false;
    }
}

void SensorManager::powerDownSensors() {
    if (initialized) {
        bme280.powerDown();
        bh1750.powerDown();
        Serial.println("Sensors powered down");
    }
}

void SensorManager::powerUpSensors() {
    if (initialized) {
        bme280.powerUp();
        bh1750.powerUp();
        Serial.println("Sensors powered up");
    }
}
