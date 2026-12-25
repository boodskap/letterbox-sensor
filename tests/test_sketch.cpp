// Runs the sketch itself against a pretend letterbox. Runs on a computer: tests/run.sh
#include <cstdio>

#include "letterbox_sensor.ino"

uint32_t fakeMs = 0;
bool fakePullUp[8] = {};
uint16_t fakeBatteryMv = 4000;
int32_t fakeHoldMin = -1;
static bool flapShut = true, doorShut = false, doorFitted = false;
bool fakeClosed(uint8_t pin) { return pin == D7 ? flapShut : doorFitted && doorShut; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static uint32_t lastRoundAt = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
  lastRoundAt = millis();
}
// Sleeps as sensor_node.h does, with its 5 seconds between two reports.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow() && millis() - lastRoundAt >= 5000) {
      early++;
      round();
    }
    CHECK(!fakePullUp[D7] && !fakePullUp[D6]);  // never left on: it would drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static void push(uint32_t ms = 400) {
  flapShut = false;
  sleepMs(ms);
  flapShut = true;
  sleepMs(300);
}
static int value(uint8_t code) { return last.values.get(code, -1); }
// open -1: not in the report
static bool says(int arrived, int open, int count) {
  return value(sensorlink::kArrived) == arrived && value(sensorlink::kOpen) == open && value(sensorlink::kCount) == count &&
         last.values.list[0].code == sensorlink::kArrived;
}

static void boxWithOneLid() {
  round();
  CHECK(says(0, -1, 0));
  early = 0;
  sleepMs(2 * 3600000);
  CHECK(early == 0);

  push();
  sleepMs(10000);
  CHECK(early == 1 && says(1, -1, 1));
  sleepMs(58 * 60000);
  CHECK(early == 1);
  sleepMs(3 * 60000);  // "arrived" ends after an hour
  CHECK(early == 2 && says(0, -1, 1));

  fakeHoldMin = 5;
  push();
  sleepMs(4 * 60000);
  push();  // a second visit keeps it on
  sleepMs(4 * 60000);
  CHECK(says(1, -1, 3));
  sleepMs(2 * 60000);
  CHECK(says(0, -1, 3));
  fakeHoldMin = -1;
}

static void boxWithADoor() {
  // Fitted with the door open, and the flap moved meanwhile
  doorFitted = true;
  push();
  sleepMs(8000);
  CHECK(value(sensorlink::kArrived) == 1);
  doorShut = true;
  sleepMs(8000);
  CHECK(says(0, 0, 4));

  // Three letters in one visit, one report
  early = 0;
  push();
  sleepMs(3000);
  push();
  sleepMs(20000);
  push();
  sleepMs(120000);
  CHECK(early == 1 && says(1, 0, 5));
  // It stays until somebody opens the door, however long that takes
  sleepMs(20 * 3600000);
  CHECK(early == 1);
  // A second visit is told too
  push();
  sleepMs(10000);
  CHECK(early == 2 && says(1, 0, 6));

  // Emptied: the flap shakes while the door is open and when it shuts, and none of that is post
  doorShut = false;
  sleepMs(6000);
  CHECK(early == 3 && says(0, 1, 6));
  push();
  sleepMs(60000);
  doorShut = true;
  sleepMs(200);
  push(200);
  sleepMs(30000);
  CHECK(early == 4 && says(0, 0, 6));

  // The owner takes hold of the flap and then opens the door: no post
  push();
  sleepMs(2000);
  doorShut = false;
  sleepMs(20000);
  CHECK(early == 5 && says(0, 1, 6));

  // The door was left open: after ten minutes post counts again
  sleepMs(11 * 60000);
  push();
  sleepMs(10000);
  CHECK(early == 6 && says(1, 1, 7));
  // Shutting the door does not empty the box
  doorShut = true;
  sleepMs(20000);
  CHECK(early == 7 && says(1, 0, 7));
}

static void trouble() {
  // Emptied and filled while the receiver was off: the latest state is told afterwards
  receiverThere = false;
  doorShut = false;
  sleepMs(20000);
  doorShut = true;
  sleepMs(20000);
  push();
  sleepMs(20000);
  receiverThere = true;
  sleepMs(6000);
  CHECK(says(1, 0, 8));
  early = 0;
  sleepMs(60000);
  CHECK(early == 0);

  // An empty battery sends nothing
  fakeBatteryMv = 3200;
  sleepMs(20000);
  doorShut = false;
  sleepMs(20000);
  CHECK(early == 0);
  fakeBatteryMv = 4000;
  sleepMs(20000);
  CHECK(early == 1 && says(0, 1, 8));
  doorShut = true;
  sleepMs(20000);

  // The board's clock goes back to 0 at 4194303999 ms, just after post came
  fakeMs = 4194300000u;
  lastRoundAt = fakeMs;
  sleepMs(1000);
  push();
  fakeMs = 0;
  sleepMs(20000);
  CHECK(says(1, 0, 9));
  early = 0;
  sleepMs(3600000);
  CHECK(early == 0);

  // A short push that lasts 150 ms is seen, wherever it falls between two looks
  for (int i = 0; i < 10; i++) {
    const int before = post.visits();
    delay(i * 10);
    flapShut = false;
    for (int t = 0; t < 150; t += 10) {
      static uint32_t next = 0;
      if (millis() >= next || t == 0) {
        reportNow();
        next = millis() + SLEEP_STEP_MS;
      }
      delay(10);
    }
    flapShut = true;
    sleepMs(70000);
    CHECK(static_cast<int>(post.visits()) == before + 1);
  }
}

int main() {
  setup();
  boxWithOneLid();
  boxWithADoor();
  trouble();
  std::printf(failures ? "%d checks failed\n" : "All letterbox sensor checks passed\n", failures);
  return failures != 0;
}
