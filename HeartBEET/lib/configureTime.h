#pragma once

#include "Arduino_SensorKit.h"
#include "time.h"

void configureTime();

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
        configureTime();
        return;
      }
    }
  }
}

void configureTime() {
  Serial.println("Enter date (DD/MM/YYYY):");

  while (Serial.available() == 0) {
  }

  String date = Serial.readStringUntil('\n');
  date.trim();

  rtc.day = date.substring(0, 2).toInt();
  rtc.month = date.substring(3, 5).toInt();
  rtc.year = date.substring(6).toInt();

  Serial.println("Enter time (HH:MM:SS):");

  while (Serial.available() == 0) {
  }

  String time = Serial.readStringUntil('\n');
  time.trim();

  rtc.hours = time.substring(0, 2).toInt();
  rtc.minutes = time.substring(3, 5).toInt();
  rtc.seconds = time.substring(6, 8).toInt();
}
