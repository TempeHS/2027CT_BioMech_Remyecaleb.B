#pragma once

#include "Arduino_SensorKit.h"
#include "time.h"

void startConfigureTime() {
  if (digitalRead(4) == HIGH) {
    delay(50);

    while (digitalRead(4) == HIGH) {
      delay(10);
    }
    delay(50);

    unsigned long startTime = millis();
    while (millis() - startTime < 300) {
      if (digitalRead(4) == HIGH) {
        return configureTime();
      }
    }
  }
  return;
}

void configureTime() {
  Serial.println("Enter date (DD/MM/YYYY):");

  while (Serial.available() == 0) {
  }

  String date = Serial.readStringUntil('\n');
  date.trim();

  rtc.day = date[0, 1];
  rtc.month = date[3, 4];
  rtc.year = date[6, 7, 8, 9];

  Serial.println("Enter time (HH:MM:SS):");

  while (Serial.available() == 0) {
  }

  String time = Serial.readStringUntil('\n');
  time.trim();

  rtc.hours = time[0, 1];
  rtc.minutes = time[3, 4];
  rtc.seconds = time[6, 7];
}
