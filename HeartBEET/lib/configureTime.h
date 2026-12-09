#pragma once

#include "Arduino_SensorKit.h"
#include "time.h"

void configureTime();

/*
void startConfigureTime() {
  static bool previousPressed = false;
  static bool waitingForSecondPress = false;
  static unsigned long firstPressTime = 0;

  bool pressed = digitalRead(4) == LOW; // use LOW if the button uses INPUT_PULLUP
  bool justPressed = pressed && !previousPressed;
  previousPressed = pressed;

  if (justPressed) {
    unsigned long now = millis();

    if (waitingForSecondPress &&
        now - firstPressTime <= 400) {
      waitingForSecondPress = false;
      configureTime();
      return;
    }

    waitingForSecondPress = true;
    firstPressTime = now;
  }

  if (waitingForSecondPress &&
      millis() - firstPressTime > 400) {
    waitingForSecondPress = false;
  }
}
*/

void configureTime() {
  Serial.println("Enter date (DD/MM/YYYY):");

  while (Serial.available() == 0) {}
  String date = Serial.readStringUntil('\n');
  date.trim();

  rtc.day = date.substring(0, 2).toInt();
  rtc.month = date.substring(3, 5).toInt();
  rtc.year = date.substring(6).toInt();

  Serial.println("Enter time (HH:MM:SS):");

  while (Serial.available() == 0) {}
  String time = Serial.readStringUntil('\n');
  time.trim();

  rtc.hours = time.substring(0, 2).toInt();
  rtc.minutes = time.substring(3, 5).toInt();
  rtc.seconds = time.substring(6, 8).toInt();

  rtc.set(rtc.year, rtc.month, rtc.day,
          rtc.hours, rtc.minutes, rtc.seconds);

  Serial.println("Time configured.");
}
