#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS++.h>
#include "display.h"
#include "config/config.h"

// LoRa and GPS objects
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);
SPIClass loraSPI(HSPI);

// Packet buffer
uint8_t packet[16];
uint8_t packetIndex = 0;
uint8_t counter = 0;


bool helloSent = false;
// GPS connection flag
bool gpsConnected = false;

uint8_t calculateCRC(uint8_t *data, int length){
  uint8_t crc = 0;
  for (int i = 0; i < length; i++)
    crc += data[i];
    return crc;
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Initializing GPS and LoRa...");
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  loraSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setSPI(loraSPI);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  setupDisplay();
  for (int i =  0; i < 3; i++) {
    statusDisplay("Initializing LoRa.");
    Serial.println("Initializing LoRa.");
    delay(1000);
    statusDisplay("Initializing LoRa..");
    Serial.println("Initializing LoRa..");
    delay(1000);
    statusDisplay("Initializing LoRa...");
    Serial.println("Initializing LoRa...");
    delay(1000);
  }
  if (!LoRa.begin(LORA_BAND)){
    statusDisplay("LoRa init failed!");
    Serial.println("LoRa init failed!");
    while(1);
  }

  statusDisplay("LoRa init succeeded!");
  Serial.println("LoRa init succeeded!");
  if(!helloSent)
  {
    LoRa.beginPacket();
    LoRa.print("hello");
    LoRa.endPacket();

    Serial.println("Hello packet sent");

  }
  drawTrackerLayout();
  updateGPS("Waiting");
  updateLoRa("Ready");

  statusDisplay("HELLO SENT");
  helloSent = true;
    

}

void loop() {
  // อ่านข้อมูลจาก GPS
  while (gpsSerial.available()) {

    gps.encode(gpsSerial.read());

    // ตรวจว่า GPS module ส่งข้อมูลมา
    if (!gpsConnected) {

      gpsConnected = true;
      updateGPS("OK");
      Serial.println("GPS module connected");

    }

  }
  if (gps.location.isUpdated()) {
    
    float lat = gps.location.lat();
    float lon = gps.location.lng();

    updateGPS("FIX");
    updateLocation(lat, lon);

    int32_t lat_i = lat * 1000000;
    int32_t lon_i = lon * 1000000;

    packetIndex = 0;

    packet[packetIndex++] = 0xAA;
    packet[packetIndex++] = counter++;
    Serial.print("Counter: ");
    Serial.println(counter - 1);
    memcpy(packet + packetIndex, &lat_i, sizeof(int32_t));
    packetIndex += 4;

    memcpy(packet + packetIndex, &lon_i, sizeof(int32_t));
    packetIndex += 4;

    packet[packetIndex++] = gps.satellites.value();

    uint8_t crc = calculateCRC(packet, packetIndex);
    packet[packetIndex++] = crc;

    LoRa.beginPacket();
    LoRa.write(packet, packetIndex);
    LoRa.endPacket();

  }
}