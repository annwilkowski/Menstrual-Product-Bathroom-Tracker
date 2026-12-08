#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <VL53L0X.h>

#define TOF_SDA 8
#define TOF_SCL 9

#define uS_TO_S_FACTOR 1000000ULL  /* Conversion factor for micro seconds to seconds */
#define TIME_TO_SLEEP  600        /* Time ESP32 will go to sleep (in seconds) */

// Wi-Fi configuration
const char* ssid = "Sarah iPhone 13";
const char* password = "12345678";
const char* hostname = "esp32";

const char* serverURL =
    "http://172.20.10.5:8000/devices/1/measurement";

const char* apiKey = "1234";

// ToF sensor configuration
const int xshut[2] = {5, 7};
const int tof_gpio[2] = {4, 6};

const float empty_stack[2] = {314, 279};
const float item_height[2] = {30.1, 18.8};

VL53L0X sensor[2]; // 0 = pads, 1 = tampons

uint16_t dist[2];
uint8_t item_count[2];
uint8_t prev_item_count[2];

bool first_measurement = true;


// Initialize ToF sensors
void initSensors() { // MAY WANT TO CONSIDER HIGH ACCURACY MODE AS WELL!
    Wire.begin(TOF_SDA, TOF_SCL);

    // Disable both sensors
    for (int i = 0; i < 2; i++) {
        pinMode(xshut[i], OUTPUT);
        digitalWrite(xshut[i], LOW); // disable
    }

    delay(10);

    // Initialize each sensor separately
    for (int i = 0; i < 2; i++) {
        pinMode(xshut[i], INPUT); // enable 
        delay(10);

        sensor[i].setTimeout(500);

        if (!sensor[i].init()) {
            Serial.print("Failed to initialize sensor ");
            Serial.println(i);
            while (1) {
                delay(100);
            }
        }
        sensor[i].setAddress(0x30 + i); // pads = 0x30, tampons = 0x31
        sensor[i].setMeasurementTimingBudget(200000); // make high accuracy
        Serial.print("Initialized sensor ");
        Serial.println(i);
    }
}


// Connect to Wi-Fi
bool connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }

    WiFi.mode(WIFI_STA);
    WiFi.setHostname(hostname);
    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi");

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 40) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nWiFi connection failed");
        return false;
    }

    Serial.println("\nWiFi connected!");
    Serial.println(WiFi.localIP());
    return true;
}


// Take measurements from both ToF sensors
bool measureInventory() {
    for (int i = 0; i < 2; i++) {
        dist[i] = sensor[i].readRangeSingleMillimeters();

        if (sensor[i].timeoutOccurred()) {
            Serial.print("TIMEOUT: Sensor ");
            Serial.println(i);
            return false;
        }

        // Print measured distance
        Serial.print("Sensor ");
        Serial.print(i);
        Serial.print(" distance: ");
        Serial.print(dist[i]);
        Serial.println(" mm");

        // Calculate inventory count
        float count = (empty_stack[i] - dist[i]) / item_height[i];
        item_count[i] = constrain(round(count), 0, 255);
    }

    Serial.print("Pad count: ");
    Serial.println(item_count[0]);
    Serial.print("Tampon count: ");
    Serial.println(item_count[1]);
    return true;
}


// Send inventory measurements to backend
bool sendMeasurement() {
    if (!connectWiFi()) {
        return false;
    }
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-device-key", apiKey);

    String json = "{\"pad_count\":" + String(item_count[0]) +
                  ",\"tampon_count\":" + String(item_count[1]) + "}";

    Serial.print("Sending: ");
    Serial.println(json);

    int responseCode = http.POST(json);

    Serial.print("HTTP response code: ");
    Serial.println(responseCode);

    if (responseCode > 0) {
        Serial.println(http.getString());
    } else {
        Serial.println(http.errorToString(responseCode));
    }
    http.end();
    return responseCode >= 200 && responseCode < 300;
}


void setup() {
    Serial.begin(115200);
    delay(1000);
    initSensors();
    connectWiFi();
    // Serial.println("\nPress Enter to take a measurement.");
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
    Serial.println("Setup ESP32 to sleep for every " + String(TIME_TO_SLEEP) + " Seconds");
    // Wait for input from Serial Monitor
    if (Serial.available() > 0) {
        char input = Serial.read();
        Serial.println("\nTaking measurements...");
        if (measureInventory()) {
            // Check whether inventory has changed
            if (first_measurement ||
                item_count[0] != prev_item_count[0] ||
                item_count[1] != prev_item_count[1]) {

                Serial.println("Inventory changed!");

                if (sendMeasurement()) {
                    // Update previous counts only if POST succeeded
                    prev_item_count[0] = item_count[0];
                    prev_item_count[1] = item_count[1];
                    first_measurement = false;
                    Serial.println("Backend updated successfully!");
                } else {Serial.println("Failed to update backend.");}
            } else {Serial.println("Inventory unchanged. No update needed.");}
        } else {Serial.println("Measurement failed. No update sent.");}
        Serial.println("\nPress Enter to take another measurement.");
    }

    delay(1000);
    Serial.println("Going to sleep now");
    Serial.flush(); 
    esp_deep_sleep_start();
}


void loop() {
    //empty since ESP goes to sleep
}