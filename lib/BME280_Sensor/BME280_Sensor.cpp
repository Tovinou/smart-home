#include "BME280_Sensor.h"

BME280_Sensor::BME280_Sensor() : initialized(false) {
}

bool BME280_Sensor::init() {
    Serial.println("Initializing BME280 sensor");
    
    if (!bme.begin(0x76)) { // Try primary address
        if (!bme.begin(0x77)) { // Try secondary address
            Serial.println("Could not find a valid BME280 sensor, check wiring!");
            return false;
        }
    }
    
    // Configure sensor settings
    bme.setSampling(Adafruit_BME280::MODE_NORMAL,     // Operating Mode
                    Adafruit_BME280::SAMPLING_X1,     // Temp. oversampling
                    Adafruit_BME280::SAMPLING_X1,     // Pressure oversampling
                    Adafruit_BME280::SAMPLING_X1,     // Humidity oversampling
                    Adafruit_BME280::FILTER_OFF,      // Filtering
                    Adafruit_BME280::STANDBY_MS_1000); // Standby time
    
    initialized = true;
    Serial.println("BME280 initialized successfully");
    return true;
}

bool BME280_Sensor::readTemperature(float* temperature) {
    if (!initialized) {
        Serial.println("BME280 not initialized");
        return false;
    }
    
    *temperature = bme.readTemperature();
    
    // Check for valid reading
    if (isnan(*temperature)) {
        Serial.println("Failed to read temperature from BME280");
        return false;
    }
    
    return true;
}

bool BME280_Sensor::readHumidity(float* humidity) {
    if (!initialized) {
        Serial.println("BME280 not initialized");
        return false;
    }
    
    *humidity = bme.readHumidity();
    
    // Check for valid reading
    if (isnan(*humidity)) {
        Serial.println("Failed to read humidity from BME280");
        return false;
    }
    
    return true;
}

bool BME280_Sensor::readPressure(float* pressure) {
    if (!initialized) {
        Serial.println("BME280 not initialized");
        return false;
    }
    
    *pressure = bme.readPressure() / 100.0F; // Convert Pa to hPa
    
    // Check for valid reading
    if (isnan(*pressure)) {
        Serial.println("Failed to read pressure from BME280");
        return false;
    }
    
    return true;
}

bool BME280_Sensor::readAllData(float* temperature, float* humidity, float* pressure) {
    if (!initialized) {
        Serial.println("BME280 not initialized");
        return false;
    }
    
    *temperature = bme.readTemperature();
    *humidity = bme.readHumidity();
    *pressure = bme.readPressure() / 100.0F;
    
    // Validate all readings
    if (isnan(*temperature) || isnan(*humidity) || isnan(*pressure)) {
        Serial.println("Failed to read data from BME280");
        return false;
    }
    
    return true;
}

void BME280_Sensor::powerDown() {
    if (initialized) {
        // Put sensor in sleep mode
        bme.setSampling(Adafruit_BME280::MODE_SLEEP);
    }
}

void BME280_Sensor::powerUp() {
    if (initialized) {
        // Restore normal mode
        bme.setSampling(Adafruit_BME280::MODE_NORMAL,
                        Adafruit_BME280::SAMPLING_X1,
                        Adafruit_BME280::SAMPLING_X1,
                        Adafruit_BME280::SAMPLING_X1,
                        Adafruit_BME280::FILTER_OFF,
                        Adafruit_BME280::STANDBY_MS_1000);
    }
}
