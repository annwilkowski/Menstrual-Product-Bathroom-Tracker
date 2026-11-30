
#include <WiFi.h>
#include <HTTPClient.h>

#define LED 2

const char* ssid = "Anna iPhone";
const char* password = "Anna1234";
const char* hostname = "esp32";

const char* serverURL =
    "http://172.20.10.3:8000/devices/1/measurement";

const char* apiKey = "1234";

void setup() {
    pinMode(LED, OUTPUT);

    Serial.begin(115200);
    delay(1000);

    // scan available networks and print (DEBUG: UNCOMMENT BELOW)
    // WiFi.mode(WIFI_STA);
    // Serial.println("Scanning WiFi networks...");
    // int networks = WiFi.scanNetworks();
    // Serial.print("Networks found: ");
    // Serial.println(networks);
    // for (int i = 0; i < networks; i++) {
    //     Serial.print(WiFi.SSID(i));
    //     Serial.print(" | RSSI: ");
    //     Serial.print(WiFi.RSSI(i));
    //     Serial.println(" dBm");
    // }

    // Connect to Wi-Fi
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
        return;
    }

    Serial.println("\nWiFi connected!");
    Serial.println(WiFi.localIP());

    // Example inventory measurements
    int padCount = 12;
    int tamponCount = 8;

    // Send measurement to backend
    HTTPClient http;

    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-device-key", apiKey);

    String json = "{\"pad_count\":" + String(padCount) +
                  ",\"tampon_count\":" + String(tamponCount) + "}";

    int responseCode = http.POST(json);

    Serial.print("HTTP response code: ");
    Serial.println(responseCode);

    if (responseCode > 0) {
        Serial.println(http.getString());
    } else {
        Serial.println(http.errorToString(responseCode));
    }

    http.end();
}

void loop() {
    digitalWrite(LED, HIGH);  // Turn the LED on
    delay(1000);                      // Wait for 1 second (1000 milliseconds)
    digitalWrite(LED, LOW);   // Turn the LED off
    delay(1000);                      // Wait for 1 second
}
