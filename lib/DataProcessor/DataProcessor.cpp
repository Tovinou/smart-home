#include "DataProcessor.h"

DataProcessor::DataProcessor() : storage_index(0), total_readings(0), storage_full(false), 
                                filter_index(0), filters_initialized(false) {
    // Initialize default thresholds
    current_thresholds = {
        .temp_min = -10.0f,
        .temp_max = 50.0f,
        .humidity_min = 0.0f,
        .humidity_max = 100.0f,
        .pressure_min = 900.0f,
        .pressure_max = 1100.0f,
        .light_min = 0.0f,
        .light_max = 100000.0f
    };
}

bool DataProcessor::init() {
    Serial.println("Initializing Data Processor");
    
    // Initialize storage
    memset(stored_readings, 0, sizeof(stored_readings));
    storage_index = 0;
    total_readings = 0;
    storage_full = false;
    
    // Initialize filters
    memset(temp_filter_buffer, 0, sizeof(temp_filter_buffer));
    memset(humidity_filter_buffer, 0, sizeof(humidity_filter_buffer));
    memset(pressure_filter_buffer, 0, sizeof(pressure_filter_buffer));
    memset(light_filter_buffer, 0, sizeof(light_filter_buffer));
    filter_index = 0;
    filters_initialized = false;
    
    // Initialize preferences
    if (!preferences.begin("data_proc", false)) {
        Serial.println("Failed to initialize preferences");
        return false;
    }
    
    // Load thresholds from NVS
    if (!loadThresholdsFromNVS()) {
        Serial.println("Failed to load thresholds from NVS, using defaults");
    }
    
    Serial.println("Data Processor initialized successfully");
    return true;
}

void DataProcessor::deinit() {
    Serial.println("Deinitializing Data Processor");
    
    // Save current thresholds
    saveThresholdsToNVS();
    preferences.end();
}

bool DataProcessor::processReading(const SensorData* raw_data, ProcessedData* processed_data) {
    if (!raw_data || !processed_data) {
        return false;
    }
    
    // Copy raw data
    processed_data->raw_data = *raw_data;
    processed_data->timestamp = millis();
    
    // Validate data
    bool validation_result = validateSensorData(raw_data);
    processed_data->quality = assessDataQuality(raw_data);
    
    if (!validation_result || processed_data->quality == DATA_QUALITY_BAD) {
        Serial.println("Invalid sensor data detected");
        processed_data->threshold_violated = false;
        return false;
    }
    
    // Apply filtering
    processed_data->filtered_temperature = applyMovingAverageFilter(raw_data->temperature, temp_filter_buffer);
    processed_data->filtered_humidity = applyMovingAverageFilter(raw_data->humidity, humidity_filter_buffer);
    processed_data->filtered_pressure = applyMovingAverageFilter(raw_data->pressure, pressure_filter_buffer);
    processed_data->filtered_light = applyMovingAverageFilter(raw_data->lightIntensity, light_filter_buffer);
    
    // Check thresholds
    processed_data->threshold_violated = isThresholdViolated(processed_data);
    
    if (processed_data->threshold_violated) {
        Serial.printf("Threshold violation detected - Temp: %.2f, Humidity: %.2f, Pressure: %.2f, Light: %.2f\n",
                     processed_data->filtered_temperature, processed_data->filtered_humidity,
                     processed_data->filtered_pressure, processed_data->filtered_light);
    }
    
    return true;
}

bool DataProcessor::storeReading(const ProcessedData* data) {
    if (!data) {
        return false;
    }
    
    // Store the reading
    stored_readings[storage_index] = *data;
    
    // Update indices
    storage_index = (storage_index + 1) % MAX_STORED_READINGS;
    total_readings++;
    
    if (total_readings >= MAX_STORED_READINGS) {
        storage_full = true;
    }
    
    Serial.printf("Stored reading %lu at index %lu\n", total_readings, storage_index);
    return true;
}

bool DataProcessor::getLatestReading(ProcessedData* data) {
    if (!data || total_readings == 0) {
        return false;
    }
    
    uint32_t latest_index = (storage_index == 0) ? MAX_STORED_READINGS - 1 : storage_index - 1;
    *data = stored_readings[latest_index];
    
    return true;
}

bool DataProcessor::getStatistics(DataStatistics* stats) {
    if (!stats || total_readings == 0) {
        return false;
    }
    
    memset(stats, 0, sizeof(DataStatistics));
    
    uint32_t count = storage_full ? MAX_STORED_READINGS : total_readings;
    stats->sample_count = count;
    
    // Initialize min/max values
    stats->min_temp = stored_readings[0].filtered_temperature;
    stats->max_temp = stored_readings[0].filtered_temperature;
    stats->min_humidity = stored_readings[0].filtered_humidity;
    stats->max_humidity = stored_readings[0].filtered_humidity;
    stats->min_pressure = stored_readings[0].filtered_pressure;
    stats->max_pressure = stored_readings[0].filtered_pressure;
    stats->min_light = stored_readings[0].filtered_light;
    stats->max_light = stored_readings[0].filtered_light;
    
    float temp_sum = 0, humidity_sum = 0, pressure_sum = 0, light_sum = 0;
    
    // Calculate statistics
    for (uint32_t i = 0; i < count; i++) {
        const ProcessedData* reading = &stored_readings[i];
        
        // Temperature
        if (reading->filtered_temperature < stats->min_temp) stats->min_temp = reading->filtered_temperature;
        if (reading->filtered_temperature > stats->max_temp) stats->max_temp = reading->filtered_temperature;
        temp_sum += reading->filtered_temperature;
        
        // Humidity
        if (reading->filtered_humidity < stats->min_humidity) stats->min_humidity = reading->filtered_humidity;
        if (reading->filtered_humidity > stats->max_humidity) stats->max_humidity = reading->filtered_humidity;
        humidity_sum += reading->filtered_humidity;
        
        // Pressure
        if (reading->filtered_pressure < stats->min_pressure) stats->min_pressure = reading->filtered_pressure;
        if (reading->filtered_pressure > stats->max_pressure) stats->max_pressure = reading->filtered_pressure;
        pressure_sum += reading->filtered_pressure;
        
        // Light
        if (reading->filtered_light < stats->min_light) stats->min_light = reading->filtered_light;
        if (reading->filtered_light > stats->max_light) stats->max_light = reading->filtered_light;
        light_sum += reading->filtered_light;
    }
    
    // Calculate averages
    stats->avg_temp = temp_sum / count;
    stats->avg_humidity = humidity_sum / count;
    stats->avg_pressure = pressure_sum / count;
    stats->avg_light = light_sum / count;
    
    return true;
}


bool DataProcessor::setThresholds(const ThresholdConfig* thresholds) {
    if (!thresholds) {
        return false;
    }
    
    current_thresholds = *thresholds;
    
    // Save to NVS
    if (!saveThresholdsToNVS()) {
        Serial.println("Failed to save thresholds to NVS");
    }
    
    Serial.println("Thresholds updated");
    return true;
}

bool DataProcessor::getThresholds(ThresholdConfig* thresholds) {
    if (!thresholds) {
        return false;
    }
    
    *thresholds = current_thresholds;
    return true;
}

bool DataProcessor::clearStorage() {
    Serial.println("Clearing data storage");
    
    memset(stored_readings, 0, sizeof(stored_readings));
    storage_index = 0;
    total_readings = 0;
    storage_full = false;
    
    return true;
}

bool DataProcessor::isThresholdViolated(const ProcessedData* data) {
    if (!data) {
        return false;
    }
    
    return (data->filtered_temperature < current_thresholds.temp_min ||
            data->filtered_temperature > current_thresholds.temp_max ||
            data->filtered_humidity < current_thresholds.humidity_min ||
            data->filtered_humidity > current_thresholds.humidity_max ||
            data->filtered_pressure < current_thresholds.pressure_min ||
            data->filtered_pressure > current_thresholds.pressure_max ||
            data->filtered_light < current_thresholds.light_min ||
            data->filtered_light > current_thresholds.light_max);
}

bool DataProcessor::exportData(String& csvData) {
    if (total_readings == 0) {
        return false;
    }
    
    uint32_t count = storage_full ? MAX_STORED_READINGS : total_readings;
    
    // CSV header
    csvData = "timestamp,temperature,humidity,pressure,light,quality\n";
    
    for (uint32_t i = 0; i < count; i++) {
        const ProcessedData* reading = &stored_readings[i];
        csvData += String(reading->timestamp) + "," +
                  String(reading->filtered_temperature, 2) + "," +
                  String(reading->filtered_humidity, 2) + "," +
                  String(reading->filtered_pressure, 2) + "," +
                  String(reading->filtered_light, 2) + "," +
                  String(reading->quality) + "\n";
    }
    
    return true;
}

// Private methods
bool DataProcessor::validateSensorData(const SensorData* data) {
    // Check for reasonable ranges
    if (data->temperature < -50.0f || data->temperature > 100.0f) {
        Serial.printf("Temperature out of range: %.2f\n", data->temperature);
        return false;
    }
    
    if (data->humidity < 0.0f || data->humidity > 100.0f) {
        Serial.printf("Humidity out of range: %.2f\n", data->humidity);
        return false;
    }
    
    if (data->pressure < 300.0f || data->pressure > 1200.0f) {
        Serial.printf("Pressure out of range: %.2f\n", data->pressure);
        return false;
    }
    
    if (data->lightIntensity < 0.0f || data->lightIntensity > 200000.0f) {
        Serial.printf("Light intensity out of range: %.2f\n", data->lightIntensity);
        return false;
    }
    
    return true;
}

float DataProcessor::applyMovingAverageFilter(float new_value, float* buffer) {
    if (!filters_initialized) {
        // Initialize all buffer values with the first reading
        for (int i = 0; i < DATA_VALIDATION_WINDOW; i++) {
            buffer[i] = new_value;
        }
        filters_initialized = true;
        return new_value;
    }
    
    // Add new value to buffer
    buffer[filter_index] = new_value;
    filter_index = (filter_index + 1) % DATA_VALIDATION_WINDOW;
    
    // Calculate moving average
    float sum = 0.0f;
    for (int i = 0; i < DATA_VALIDATION_WINDOW; i++) {
        sum += buffer[i];
    }
    
    return sum / DATA_VALIDATION_WINDOW;
}

DataQuality DataProcessor::assessDataQuality(const SensorData* data) {
    // Simple quality assessment based on data validity
    if (isnan(data->temperature) || isnan(data->humidity) || 
        isnan(data->pressure) || isnan(data->lightIntensity)) {
        return DATA_QUALITY_BAD;
    }
    
    // Check for suspicious values (could be sensor malfunction)
    if (data->temperature == 0.0f && data->humidity == 0.0f && data->pressure == 0.0f) {
        return DATA_QUALITY_SUSPECT;
    }
    
    return DATA_QUALITY_GOOD;
}

bool DataProcessor::loadThresholdsFromNVS() {
    size_t len = preferences.getBytesLength("thresholds");
    if (len != sizeof(ThresholdConfig)) {
        return false;
    }
    
    return preferences.getBytes("thresholds", &current_thresholds, sizeof(ThresholdConfig)) == sizeof(ThresholdConfig);
}

bool DataProcessor::saveThresholdsToNVS() {
    return preferences.putBytes("thresholds", &current_thresholds, sizeof(ThresholdConfig)) == sizeof(ThresholdConfig);
}
