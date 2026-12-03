/* This example shows how to use continuous mode to take
range measurements with the VL53L0X. It is based on
vl53l0x_ContinuousRanging_Example.c from the VL53L0X API.

The range readings are in units of mm. */

#include <Wire.h>
#include <VL53L0X.h>

#define MM_TO_INCH  25.4f
#define EMPTY_STACK 9.875 // Distance in inches

#define TOF_SDA 8
#define TOF_SCL 9

const int xshut[2] = {5, 7};
const int tof_gpio[2] = {4, 6};

const float empty_stack[2] = {9.875, 9.875};
const float item_height[2] = {1.0, 0.625};

VL53L0X sensor[2]; // 1 = pads, 2 = tampons

uint16_t dist[2]; // Distance from sensor to product
uint8_t item_count[2]; // current item count
uint8_t prev_item_count[2]; // previous item count

void setup()
{
    Serial.begin(9600);
    Wire.begin(TOF_SDA, TOF_SCL);

    // Disable both sensors (so that we can enable and assign diff addresses seperately)
    for (int i = 0; i < 2; i++) {
        pinMode(xshut[i], OUTPUT);
        digitalWrite(xshut[i], LOW);  // disable
    }

    delay(10);

     // Initialize each sensor separately
    for (int i = 0; i < 2; i++) {
        pinMode(xshut[i], INPUT); // enable 
        delay(10);

        sensor[i].setTimeout(500);

        if (!sensor[i].init()) {
            Serial.println("Failed to initialize sensor!");
            while (1) {}
        }

        sensor[i].setAddress(0x30 + i); // pads = 0x30, tampons = 0x31
    }
}

void loop()
{
    // Serial.print(sensor.readRangeContinuousMillimeters());
    // if (sensor.timeoutOccurred()) { Serial.print(" TIMEOUT"); }
    for(int i = 0; i < 2; i++){
        dist[i] = sensor[i].readRangeSingleMillimeters();

        // for debugging print distance measured
        Serial.print("Sensor ");
        Serial.print(i);
        Serial.print(" distance: ");
        Serial.print(dist[i]);
        Serial.println(" mm");

        if (sensor[i].timeoutOccurred()) {
            Serial.print("TIMEOUT: Sensor ");
            Serial.println(i);
            continue;
        }

        item_count[i] = (EMPTY_STACK - dist[i]/MM_TO_INCH)/item_height[i]; // diameter of tampon is 0.625"

        // Print inventory if it changed
        if (item_count[i] != prev_item_count[i]) {

            if (i == 0) {
                Serial.print("Pad count: ");
            } else {
                Serial.print("Tampon count: ");
            }

            Serial.println(item_count[i]);
            prev_item_count[i] = item_count[i];
        }
    }
    
    delay(1000);

    // sleep(5000); // uncomment for deployment
}