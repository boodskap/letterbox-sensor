// Letterbox sensor: Seeed XIAO nRF52840 + Wio-SX1262 + one or two magnetic door contacts. It tells
// the home receiver or a LoRaWAN gateway when post arrives and when the box is opened. What counts
// as post is in post_watch.h. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which
// every sensor product shares.
#include "sensor_node.h"

#include "post_watch.h"

PostWatch post(D7, D6);  // the flap's contact and the door's contact

void look() { post.look(setting(sensorlink::kHoldMin) * 60000UL); }

void prepareSensor() {}

// Measuring the battery costs charge, and news can wait for hours if the receiver is off.
bool batteryIsGood() {
  static uint32_t lookedAt = 0;
  static bool looked = false, good = false;
  if (!looked || millis() - lookedAt >= 10000) {
    good = readBatteryMv() >= BATTERY_STOP_MV;
    lookedAt = millis();
    looked = true;
  }
  return good;
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  return post.news() && batteryIsGood();
}

void measure(sensorlink::Report& report, float) {
  look();
  post.sending();
  report.values.add(sensorlink::kArrived, post.arrived());
  if (post.hasDoor()) report.values.add(sensorlink::kOpen, post.isOpen());
  report.values.add(sensorlink::kCount, post.visits());
}

void reported(bool delivered) { post.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
