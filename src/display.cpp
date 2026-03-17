#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "config/config.h"
#include "display.h"

Adafruit_ST7789 display = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);


void statusDisplay(const char* message) {
  display.fillRect(0, 20, 240, 20, ST77XX_BLACK); // clear เฉพาะ status bar
  display.setTextColor(ST77XX_GREEN);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println(message);
}
void setupDisplay() {
  display.init(135, 240);
  display.setRotation(1);
  display.fillScreen(ST77XX_BLACK);
  display.setTextColor(ST77XX_RED);
  display.setTextSize(1);
  display.setCursor(10, 10);
  display.println("LoRa GPS Tracker");
  Serial.print("LoRa GPS Tracker");
}
void drawTrackerLayout() {
  display.fillScreen(ST77XX_BLACK);
  display.setTextColor(ST77XX_RED);
  // display.drawRect(10, 50, 220, 120, ST77XX_WHITE); // ขอบเขตของแผนที่
  display.setTextColor(ST77XX_GREEN);
  display.setTextSize(2);
  display.setCursor(10,10);
  display.println("LoRa GPS Tracker");
  display.setTextColor(ST77XX_CYAN);
  display.setTextSize(1);
  display.setCursor(10,35);
  display.println("GPS  :");
  display.setCursor(10,50);
  display.println("LoRa :");
  display.setCursor(10,65);
  display.println("LAT  :");
  display.setCursor(10,80);
  display.println("LON  :");
  display.setCursor(10,95);
  display.println("RSSI :");
  display.setCursor(10,110);
  display.println("CNT  :");
}

void updateGPS(const char* status){
  display.fillRect(70,35,120,10,ST77XX_BLACK);
  display.setTextColor(ST77XX_RED);
  display.setCursor(70,35);
  display.print(status);

}
void updateLoRa(const char* status){
  display.fillRect(70,50,120,10,ST77XX_BLACK);
  display.setTextColor(ST77XX_ORANGE);
  display.setCursor(70,50);
  display.print(status);

}
void updateLocation(float lat, float lon){
  display.fillRect(70,65,160,20,ST77XX_BLACK);
  display.setTextColor(ST77XX_YELLOW);
  display.setCursor(70,65);
  display.print(lat,6);
  display.setCursor(70,80);
  display.print(lon,6);

}
void updateRSSI(int rssi){
  display.fillRect(70,95,120,10,ST77XX_BLACK);
  display.setTextColor(ST77XX_MAGENTA);
  display.setCursor(70,95);
  display.print(rssi);
}

void updateCounter(uint8_t counter){
  display.fillRect(70,110,100,10,ST77XX_BLACK);
  display.setCursor(70,110);
  display.print(counter);

}