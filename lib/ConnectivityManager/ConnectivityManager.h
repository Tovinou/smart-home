#ifndef CONNECTIVITY_MANAGER_H
#define CONNECTIVITY_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "SensorManager.h"
#include "DataProcessor.h"

class ConnectivityManager {
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    String deviceId;
    String mqttBroker;
    int mqttPort;
    String mqttUsername;
    String mqttPassword;
    String wifiSSID;
    String wifiPassword;
    
    unsigned long lastHeartbeat;
    unsigned long heartbeatInterval;
    bool connected;
    
    // Callback function pointer for command processing
    typedef void (*CommandCallback)(const String& command, DynamicJsonDocument& params);
    CommandCallback commandCallback;
    
    // Private methods
    void mqttCallback(char* topic, byte* payload, unsigned int length);
    static void staticMqttCallback(char* topic, byte* payload, unsigned int length);
    bool reconnectMQTT();
    void processCommand(const String& command, DynamicJsonDocument& params);
    
    static ConnectivityManager* instance; // For static callback
    
public:
    ConnectivityManager();
    bool init(const String& ssid, const String& password, 
              const String& broker, int port, 
              const String& username, const String& mqttPass,
              const String& devId);
    bool connectWiFi();
    bool connectMQTT();
    bool isConnected();
    void loop();
    
    // Publishing methods
    bool publishSensorData(const ProcessedData& data);
    bool publishAlert(const ProcessedData& data);
    bool publishHeartbeat();
    bool publishDeviceStatus();
    
    // Subscription methods
    bool subscribeToCommands();
    void setCommandCallback(CommandCallback callback);
    
    // Utility methods
    void disconnect();
    String getConnectionStatus();
};

#endif
