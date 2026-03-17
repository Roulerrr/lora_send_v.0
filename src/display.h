#ifndef DISPLAY_H
#define DISPLAY_H
#include <stdint.h>
void setupDisplay();
void statusDisplay(const char* message);
void drawTrackerLayout();
void updateGPS(const char* status);
void updateLoRa(const char* status);
void updateLocation(float lat, float lon);
void updateRSSI(int rssi);
void updateCounter(uint8_t counter);

#endif