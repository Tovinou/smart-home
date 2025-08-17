#include "BH1750_Sensor.h"

BH1750_Sensor::BH1750_Sensor() : initialized(false) {
}

bool BH1750_Sensor::init() {
    Serial.println("Initializing BH1750 sensor");
    
    if (!lightMeter.begin()) {
        Serial.println("Could not find a valid BH1750 sensor, check wiring!");
        return false;
    }
    
    initialized = true;
    Serial.println("BH1750 initialized successfully");
    return true;
}

bool BH1750_Sensor::readLight(float* lightIntensity) {
    if (!initialized) {
        Serial.println("BH1750 not initialized");
        return false;
    }
    
    *lightIntensity = lightMeter.readLightLevel();
    
    // Check for valid reading (BH1750 returns -1 on error)
    if (*lightIntensity < 0) {
        Serial.println("Failed to read light intensity from BH1750");
        return false;
    }
    
    return true;
}

void BH1750_Sensor::powerDown() {
    if (initialized) {
        // Send power down command via I2C
        Wire.beginTransmission(0x23); // Default BH1750 address
        Wire.write(0x00); // Power down command
        Wire.endTransmission();
    }
}

void BH1750_Sensor::powerUp() {
    if (initialized) {
        // Send power on command via I2C
        Wire.beginTransmission(0x23); // Default BH1750 address
        Wire.write(0x01); // Power on command
        Wire.endTransmission();
        
        delay(10); // Wait for power up
        lightMeter.configure(BH1750::CONTINUOUS_HIGH_RES_MODE);
        delay(180); // Wait for first measurement
    }
}

bool BH1750_Sensor::setMode(uint8_t mode) {
    if (!initialized) {
        return false;
    }
    
    BH1750::Mode bh1750Mode;
    switch (mode) {
        case 0x10: // CONTINUOUS_HIGH_RES_MODE
            bh1750Mode = BH1750::CONTINUOUS_HIGH_RES_MODE;
            break;
        case 0x11: // CONTINUOUS_HIGH_RES_MODE_2
            bh1750Mode = BH1750::CONTINUOUS_HIGH_RES_MODE_2;
            break;
        case 0x13: // CONTINUOUS_LOW_RES_MODE
            bh1750Mode = BH1750::CONTINUOUS_LOW_RES_MODE;
            break;
        default:
            bh1750Mode = BH1750::CONTINUOUS_HIGH_RES_MODE;
            break;
    }
    
    lightMeter.configure(bh1750Mode);
    return true;
}
