#include "lib/displayHeartrate.h"
#include "lib/readHeartrate.h"
#include "lib/buzz.h"
#include "lib/displayTime.h"
#include "lib/time.h"
#include "lib/setupPieces.h"
#include "lib/configureTime.h"

int maxHeartrate;
int minHeartrate;

void setup() {
  Serial.begin(115200);
  setupPieces();
  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000, true);
  #endif

  maxHeartrate = 105;
  minHeartrate = 55;
  rtc.set(2026, 11, 11, 23, 59, 40);   // y, m, d, h, min, s
}

void loop() {
  unsigned char heartRate = readHeartrate();
  rtc.update();

  if (digitalRead(4)) {
    delay(300);
    if (!digitalRead(4)){
      configureTime();
    }
  }

  if (heartRate > maxHeartrate || heartRate < minHeartrate) {
    buzz1(5); // Pin D5
    Serial.println("Buzz1");
  }
  Serial.println(heartRate);

  bool first = true;
  bool showedHeartrate = false;
  while (holdingButton()) {
    displayHeartrate(readHeartrate(), first); // clears the screen on the first pass
    first = false;
    showedHeartrate = true;
    if (heartRate > maxHeartrate || heartRate < minHeartrate) {
      Serial.println("Buzz2");
      buzz2(5);
    }
  }

  if (showedHeartrate) {
    Oled.clear(); // wipe the heart rate screen before drawing the time
  }
  displayTime(rtc.year, rtc.month, rtc.day, rtc.hours, rtc.minutes, rtc.seconds);
  delay(500);
}
