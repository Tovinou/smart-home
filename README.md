Smart Environment Monitor

A robust IoT environmental monitoring system built with ESP32 using Arduino framework and PlatformIO, featuring BME280 and BH1750 sensors for comprehensive environmental data collection.

Features
- Multi-sensor Data Collection: Temperature, humidity, pressure, and light intensity
- Modular C++ Architecture: Object-oriented design with separate classes for BME280 and BH1750 sensors
- Advanced Data Processing: Real-time filtering, validation, and local storage with moving averages
- Cloud Connectivity: Secure MQTT communication with major IoT platforms
- Power Management: Intelligent deep sleep modes for extended battery life
- Real-time Alerts: Configurable thresholds with LED indicators and cloud notifications
- Remote Management: Cloud-based device control and configuration
- Data Visualization: JSON-formatted telemetry for easy integration
- Comprehensive Testing: Modular test suite with Unity framework

Architecture
The system follows a modular C++ design with clear separation of concerns:
├── src/
│   └── main.cpp              # Main application entry point
├── lib/
│   ├── BME280_Sensor/        # BME280 sensor class (temperature, humidity, pressure)
│   ├── BH1750_Sensor/        # BH1750 light sensor class
│   ├── SensorManager/        # Unified sensor coordination
│   ├── DataProcessor/        # Data filtering, validation, and storage
│   ├── ConnectivityManager/  # WiFi and MQTT connectivity
│   └── PowerManager/         # Power optimization and sleep management
├── include/
│   └── config.h              # Project configuration
├── test/
│   ├── test_main.cpp         # Test coordinator
│   ├── test_bme280.cpp       # BME280 sensor tests
│   ├── test_bh1750.cpp       # BH1750 sensor tests
│   ├── test_data_processor.cpp # Data processing tests
│   ├── test_connectivity.cpp # MQTT and WiFi tests
│   ├── test_power_manager.cpp # Power management tests
│   └── test_integration.cpp  # End-to-end integration tests
└── data/
    └── config.json           # Runtime configuration

Data Processing Pipeline
   1. Sensor Reading: Individual sensor classes collect raw data
   2. Data Validation: Quality assessment and outlier detection
   3. Filtering: Moving average filters for noise reduction
   4. Local Storage: Circular buffer with up to 100 readings
   5. Threshold Monitoring: Configurable limits with violation detection
   6. Cloud Transmission: Processed data sent via MQTT

Hardware Requirements
- ESP32-WROOM-32 development board
- BME280 sensor (I2C interface)
- BH1750 light sensor (I2C interface)
- Status and alert LEDs
- Li-Po battery (optional, for portable operation)
- Pull-up resistors (4.7kΩ) for I2C lines

Pin Configuration
| Component | ESP32 Pin | Description |
|-----------|-----------|-------------|
| BME280 SDA | GPIO 21 | I2C Data Line |
| BME280 SCL | GPIO 22 | I2C Clock Line |
| BH1750 SDA | GPIO 21 | I2C Data Line (shared) |
| BH1750 SCL | GPIO 22 | I2C Clock Line (shared) |
| Status LED | GPIO 2 | Connection status indicator |
| Alert LED | GPIO 4 | Threshold violation indicator |
| Wake-up Button | GPIO 0 | Deep sleep wake-up trigger |
| Battery Monitor | ADC1_CH0 | Battery voltage measurement |

Software Setup
  Prerequisites
    1. Install PlatformIO IDE or PlatformIO Core
    2. Install ESP32 platform for PlatformIO
    3. Clone this repository

Project Structure
The modular C++ design allows for easy maintenance and testing:
   - Sensor Classes: Independent BME280_Sensor and BH1750_Sensor classes
   - DataProcessor: Centralized data handling with filtering and validation
   - Manager Classes: Unified interfaces for sensors, connectivity, and power
   - Test Suite: Comprehensive testing for each class and integration scenarios

Configuration
1. Update WiFi credentials in `include/config.h`:
   #define WIFI_SSID "Your_WiFi_Network"
   #define WIFI_PASSWORD "Your_WiFi_Password"

2. Configure MQTT broker settings:
   #define MQTT_BROKER_URL "mqtts://your-broker.com:8883"
   #define MQTT_USERNAME "your_username"
   #define MQTT_PASSWORD "your_password"
   #define DEVICE_ID "unique_device_identifier"

3. Adjust sensor thresholds as needed:
   #define TEMP_THRESHOLD_HIGH 35.0    // °C
   #define TEMP_THRESHOLD_LOW 5.0      // °C
   #define HUMIDITY_THRESHOLD_HIGH 80.0 // %
   #define HUMIDITY_THRESHOLD_LOW 20.0  // %
   #define LIGHT_THRESHOLD_LOW 10.0     // lux

Building and Uploading
bash
 Build the project
pio run

Upload to ESP32
 pio run --target upload

Monitor serial output
 pio device monitor

Run tests
 pio test

Clean build files
 pio run --target clean

Cloud Platform Integration

AWS IoT Core
   1. Create an IoT Thing in AWS IoT Console
   2. Download certificates and keys
   3. Update MQTT configuration:
   #define USE_AWS_IOT
   #define MQTT_BROKER_URL "ssl://your-endpoint.iot.region.amazonaws.com:8883"

Google Cloud IoT Core
1. Create a device registry and device
2. Generate JWT tokens for authentication
3. Update configuration:
   #define USE_GOOGLE_CLOUD_IOT
   #define MQTT_BROKER_URL "ssl://mqtt.googleapis.com:8883"
   \`\`\`

### Azure IoT Hub

1. Create an IoT Hub and device identity
2. Get connection string
3. Update configuration:
   \`\`\`cpp
   #define USE_AZURE_IOT
   #define MQTT_BROKER_URL "ssl://your-hub.azure-devices.net:8883"
   \`\`\`

## MQTT Topics

### Published Topics

- `devices/{device_id}/telemetry` - Sensor data
- `devices/{device_id}/alerts` - Threshold violations
- `devices/{device_id}/heartbeat` - Device status
- `devices/{device_id}/status` - Detailed device information

### Subscribed Topics

- `devices/{device_id}/commands` - Remote commands

### Sample Messages

#### Telemetry Data
\`\`\`json
{
  "device_id": "smart_env_monitor_001",
  "timestamp": 1640995200000,
  "temperature": 23.5,
  "humidity": 65.2,
  "pressure": 1013.25,
  "light_intensity": 450.0
}
\`\`\`

#### Alert Message
\`\`\`json
{
  "device_id": "smart_env_monitor_001",
  "timestamp": 1640995200000,
  "alert_type": "threshold_violation",
  "temperature": 36.2,
  "humidity": 85.1,
  "pressure": 1013.25,
  "light_intensity": 5.0
}
\`\`\`

## Remote Commands

Send commands via MQTT to control the device:

### Get Device Status
\`\`\`json
{
  "command": "get_status"
}
\`\`\`

### Set Sleep Interval
\`\`\`json
{
  "command": "set_sleep_interval",
  "interval": 600
}
\`\`\`

### Restart Device
\`\`\`json
{
  "command": "restart"
}
\`\`\`

### Enter Deep Sleep
\`\`\`json
{
  "command": "deep_sleep",
  "duration": 3600
}
\`\`\`

## Power Management

The system implements several power-saving features:

- **Deep Sleep Mode**: Automatically enters deep sleep during idle periods
- **Sensor Power Management**: Powers down sensors when not in use
- **Configurable Wake-up**: Timer-based and GPIO-triggered wake-up
- **Battery Monitoring**: Tracks battery voltage and enters low-power mode when needed

### Power Consumption

- **Active Mode**: ~80mA (WiFi + sensors active)
- **Deep Sleep**: ~10µA (wake-up timer active)
- **Battery Life**: 30+ days with 3000mAh battery (5-minute intervals)

## Data Processing Features

The DataProcessor class includes advanced data processing capabilities:

### Data Validation
- **Range Checking**: Validates sensor readings against expected ranges
- **Quality Assessment**: Assigns quality scores to readings
- **Outlier Detection**: Identifies and handles anomalous values

### Filtering
- **Moving Average**: Configurable window size for noise reduction
- **Real-time Processing**: Continuous filtering without buffering delays
- **Adaptive Filtering**: Adjusts based on data quality

### Local Storage
- **Circular Buffer**: Stores up to 100 recent readings
- **Statistics**: Maintains min, max, and average values
- **Data Export**: CSV format for analysis and backup

### Threshold Management
- **Configurable Limits**: Set custom thresholds for each sensor
- **Violation Detection**: Real-time monitoring with immediate alerts
- **Hysteresis**: Prevents alert flooding with configurable deadbands

## Testing

The project includes a comprehensive test suite using the Unity framework:

### Running Tests

\`\`\`bash
# Build and run all tests
pio test

# Run specific test environments
pio test -e esp32dev

# Run tests with verbose output
pio test -v

# Run specific test files
pio test --filter "test_bme280"
\`\`\`

### Test Coverage

- **Unit Tests**: Individual class testing
- **Integration Tests**: End-to-end system validation
- **Hardware Tests**: Sensor communication and calibration
- **Power Tests**: Sleep modes and battery management
- **Connectivity Tests**: WiFi and MQTT functionality

### Test Modules

1. **test_bme280.cpp**: BME280_Sensor class validation
2. **test_bh1750.cpp**: BH1750_Sensor class testing
3. **test_data_processor.cpp**: DataProcessor class tests
4. **test_connectivity.cpp**: ConnectivityManager tests
5. **test_power_manager.cpp**: PowerManager class tests
6. **test_integration.cpp**: Full system integration scenarios

## Troubleshooting

### Common Issues

1. **Sensor Not Detected**
   - Check I2C connections and pull-up resistors
   - Verify sensor addresses (BME280: 0x76, BH1750: 0x23)

2. **WiFi Connection Failed**
   - Verify SSID and password
   - Check signal strength
   - Ensure 2.4GHz network (ESP32 doesn't support 5GHz)

3. **MQTT Connection Issues**
   - Verify broker URL and credentials
   - Check firewall settings
   - Ensure certificates are properly configured

4. **High Power Consumption**
   - Check deep sleep configuration
   - Verify sensor power-down sequence
   - Monitor for stuck tasks

### Debug Commands

\`\`\`bash
# Monitor serial output with filtering
pio device monitor --filter esp32_exception_decoder

# Check build information
pio run --verbose

# View library dependencies
pio lib list

# Clean and rebuild
pio run --target clean && pio run
\`\`\`

## PlatformIO Configuration

The project uses PlatformIO with the following key configurations:

- **Framework**: Arduino
- **Platform**: ESP32
- **Board**: ESP32 Dev Module
- **Libraries**: Wire, WiFi, PubSubClient, ArduinoJson, Unity (for testing)

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Push to the branch
5. Create a Pull Request

## Support

For issues and questions:
- Create an issue on GitHub
- Check the troubleshooting section
- Review PlatformIO and Arduino ESP32 documentation
