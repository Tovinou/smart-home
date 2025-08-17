#include "ConnectivityManager.h"

// Static instance for callback
ConnectivityManager* ConnectivityManager::instance = nullptr;

ConnectivityManager::ConnectivityManager() : mqttClient(wifiClient), 
    lastHeartbeat(0), heartbeatInterval(60000), connected(false), commandCallback(nullptr) {
    instance = this;
}

bool ConnectivityManager::init(const String& ssid, const String& password, 
                              const String& broker, int port, 
                              const String& username, const String& mqttPass,
                              const String& devId) {
    Serial.println("Initializing Connectivity Manager");
    
    wifiSSID = ssid;
    wifiPassword = password;
    mqttBroker = broker;
    mqttPort = port;
    mqttUsername = username;
    mqttPassword = mqttPass;
    deviceId = devId;
    
    // Setup MQTT client
    mqttClient.setServer(mqttBroker.c_str(), mqttPort);
    mqttClient.setCallback(staticMqttCallback);
    mqttClient.setBufferSize(1024);
    
    Serial.println("Connectivity Manager initialized");
    return true;
}

bool ConnectivityManager::connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }
    
    Serial.printf("Connecting to WiFi: %s\n", wifiSSID.c_str());
    WiFi.begin((char*)wifiSSID.c_str(), wifiPassword.c_str());
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println();
        Serial.printf("WiFi connected! IP: %s\n", WiFi.localIP().toString().c_str());
        return true;
    } else {
        Serial.println("\nWiFi connection failed!");
        return false;
    }
}

bool ConnectivityManager::connectMQTT() {
    if (mqttClient.connected()) {
        return true;
    }
    
    if (WiFi.status() != WL_CONNECTED) {
        if (!connectWiFi()) {
            return false;
        }
    }
    
    Serial.printf("Connecting to MQTT broker: %s:%d\n", mqttBroker.c_str(), mqttPort);
    
    if (mqttClient.connect(deviceId.c_str(), mqttUsername.c_str(), mqttPassword.c_str())) {
        Serial.println("MQTT connected!");
        connected = true;
        
        // Subscribe to commands
        subscribeToCommands();
        
        // Send initial heartbeat
        publishHeartbeat();
        
        return true;
    } else {
        Serial.printf("MQTT connection failed, rc=%d\n", mqttClient.state());
        connected = false;
        return false;
    }
}

bool ConnectivityManager::isConnected() {
    return WiFi.status() == WL_CONNECTED && mqttClient.connected();
}

void ConnectivityManager::loop() {
    // Maintain MQTT connection
    if (!mqttClient.connected()) {
        reconnectMQTT();
    } else {
        mqttClient.loop();
    }
    
    // Send periodic heartbeat
    unsigned long now = millis();
    if (now - lastHeartbeat > heartbeatInterval) {
        publishHeartbeat();
        lastHeartbeat = now;
    }
}

bool ConnectivityManager::publishSensorData(const ProcessedData& data) {
    if (!isConnected()) {
        return false;
    }
    
    DynamicJsonDocument doc(1024);
    doc["device_id"] = deviceId;
    doc["timestamp"] = data.timestamp;
    doc["temperature"] = data.filtered_temperature;
    doc["humidity"] = data.filtered_humidity;
    doc["pressure"] = data.filtered_pressure;
    doc["light_intensity"] = data.filtered_light;
    doc["quality"] = data.quality;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String topic = "devices/" + deviceId + "/telemetry";
    
    bool result = mqttClient.publish(topic.c_str(), jsonString.c_str(), true);
    if (result) {
        Serial.println("Published sensor data");
    } else {
        Serial.println("Failed to publish sensor data");
    }
    
    return result;
}

bool ConnectivityManager::publishAlert(const ProcessedData& data) {
    if (!isConnected()) {
        return false;
    }
    
    DynamicJsonDocument doc(1024);
    doc["device_id"] = deviceId;
    doc["timestamp"] = data.timestamp;
    doc["alert_type"] = "threshold_violation";
    doc["temperature"] = data.filtered_temperature;
    doc["humidity"] = data.filtered_humidity;
    doc["pressure"] = data.filtered_pressure;
    doc["light_intensity"] = data.filtered_light;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String topic = "devices/" + deviceId + "/alerts";
    
    bool result = mqttClient.publish(topic.c_str(), jsonString.c_str(), true);
    if (result) {
        Serial.println("Published alert");
    } else {
        Serial.println("Failed to publish alert");
    }
    
    return result;
}

bool ConnectivityManager::publishHeartbeat() {
    if (!isConnected()) {
        return false;
    }
    
    DynamicJsonDocument doc(1024);
    doc["device_id"] = deviceId;
    doc["timestamp"] = millis();
    doc["status"] = "online";
    doc["uptime"] = millis() / 1000;
    doc["free_heap"] = ESP.getFreeHeap();
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String topic = "devices/" + deviceId + "/heartbeat";
    
    bool result = mqttClient.publish(topic.c_str(), jsonString.c_str());
    if (result) {
        Serial.println("Published heartbeat");
    }
    
    return result;
}

bool ConnectivityManager::publishDeviceStatus() {
    if (!isConnected()) {
        return false;
    }
    
    DynamicJsonDocument doc(1024);
    doc["device_id"] = deviceId;
    doc["timestamp"] = millis();
    doc["uptime"] = millis() / 1000;
    doc["free_heap"] = ESP.getFreeHeap();
    doc["wifi_rssi"] = WiFi.RSSI();
    doc["ip_address"] = WiFi.localIP().toString();
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String topic = "devices/" + deviceId + "/status";
    
    bool result = mqttClient.publish(topic.c_str(), jsonString.c_str(), true);
    if (result) {
        Serial.println("Published device status");
    }
    
    return result;
}

bool ConnectivityManager::subscribeToCommands() {
    if (!isConnected()) {
        return false;
    }
    
    String topic = "devices/" + deviceId + "/commands";
    bool result = mqttClient.subscribe(topic.c_str(), 1);
    
    if (result) {
        Serial.printf("Subscribed to commands topic: %s\n", topic.c_str());
    } else {
        Serial.println("Failed to subscribe to commands topic");
    }
    
    return result;
}

void ConnectivityManager::setCommandCallback(CommandCallback callback) {
    commandCallback = callback;
}

void ConnectivityManager::disconnect() {
    if (mqttClient.connected()) {
        mqttClient.disconnect();
    }
    WiFi.disconnect();
    connected = false;
    Serial.println("Disconnected from WiFi and MQTT");
}

String ConnectivityManager::getConnectionStatus() {
    String status = "WiFi: ";
    status += (WiFi.status() == WL_CONNECTED) ? "Connected" : "Disconnected";
    status += ", MQTT: ";
    status += mqttClient.connected() ? "Connected" : "Disconnected";
    return status;
}

// Private methods
void ConnectivityManager::staticMqttCallback(char* topic, byte* payload, unsigned int length) {
    if (instance) {
        instance->mqttCallback(topic, payload, length);
    }
}

void ConnectivityManager::mqttCallback(char* topic, byte* payload, unsigned int length) {
    // Convert payload to string
    String message;
    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    
    Serial.printf("MQTT message received on %s: %s\n", topic, message.c_str());
    
    // Parse JSON command
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, message);
    
    if (error) {
        Serial.printf("Failed to parse JSON command: %s\n", error.c_str());
        return;
    }
    
    if (doc.containsKey("command")) {
        String command = doc["command"];
        processCommand(command, doc);
    }
}

bool ConnectivityManager::reconnectMQTT() {
    if (WiFi.status() != WL_CONNECTED) {
        connectWiFi();
    }
    
    if (WiFi.status() == WL_CONNECTED && !mqttClient.connected()) {
        Serial.println("Attempting MQTT reconnection...");
        return connectMQTT();
    }
    
    return false;
}

void ConnectivityManager::processCommand(const String& command, DynamicJsonDocument& params) {
    Serial.printf("Processing command: %s\n", command.c_str());
    
    if (command == "get_status") {
        publishDeviceStatus();
    } else if (command == "restart") {
        Serial.println("Restarting device...");
        ESP.restart();
    } else if (command == "deep_sleep") {
        if (params.containsKey("duration")) {
            int duration = params["duration"];
            Serial.printf("Entering deep sleep for %d seconds\n", duration);
            esp_deep_sleep(duration * 1000000ULL);
        }
    } else {
        // Call external command callback if set
        if (commandCallback) {
            commandCallback(command, params);
        } else {
            Serial.printf("Unknown command: %s\n", command.c_str());
        }
    }
}
