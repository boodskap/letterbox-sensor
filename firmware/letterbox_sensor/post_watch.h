// Tells post from an owner who empties the box, out of two contacts: one at the flap where post
// goes in, and one at the door where it is taken out. The door contact may be left out, for a box
// with one lid. It knows nothing about the radio.
#pragma once
#include <Arduino.h>
#include <stdint.h>

#include "contact_watch.h"

class PostWatch {
 public:
  PostWatch(uint8_t flapPin, uint8_t doorPin) : flap_(flapPin), door_(doorPin) {}

  // Looks at both contacts. Call it often. holdMs: without a door contact, "arrived" ends this
  // long after the last push.
  void look(uint32_t holdMs) {
    flap_.look(0);
    door_.look(0);
    const uint32_t now = millis();
    if (!hasDoor_ && !door_.isOpen()) {
      // With nothing connected it always looks open, so there is a contact. The sensor was fitted
      // with the door open: what the flap did until now was not post.
      hasDoor_ = true;
      now_.arrived = waiting_ = false;
      doorMovedAt_ = now;
      doorMoved_ = true;
    }

    const uint32_t pushes = flap_.opens(), doorOpens = door_.opens();
    const bool pushed = pushes != pushes_, doorOpened = doorOpens != doorOpens_;
    pushes_ = pushes;
    doorOpens_ = doorOpens;

    if (hasDoor_ && doorOpened) {
      now_.arrived = false;
      waiting_ = false;  // the flap moved because somebody took hold of the box
    }
    if (hasDoor_ && door_.isOpen() != doorWasOpen_) {
      doorWasOpen_ = door_.isOpen();
      doorMovedAt_ = now;
      doorMoved_ = true;
    }
    now_.open = hasDoor_ && door_.isOpen();

    if (pushed && !fromTheDoor(now)) {
      // Several letters, or several tries with a thick one, are one visit
      if (!visited_ || now - pushedAt_ >= kSameVisitMs || !now_.arrived) {
        if (!waiting_) waitingSince_ = now;
        waiting_ = true;
      }
      visited_ = true;
      pushedAt_ = now;
    }
    if (waiting_ && now - waitingSince_ >= kDoorFirstMs) {
      waiting_ = false;
      now_.arrived = true;
      now_.visits++;
    }
    if (!hasDoor_ && now_.arrived && !waiting_ && now - pushedAt_ >= holdMs) now_.arrived = false;
  }

  bool arrived() const { return now_.arrived; }
  bool hasDoor() const { return hasDoor_; }  // true once the door contact was seen shut
  bool isOpen() const { return now_.open; }
  uint32_t visits() const { return now_.visits; }  // since power-up

  // True while the receiver has not heard the latest.
  bool news() const { return !everTold_ || !(now_ == told_); }

  // Call sending() when a report is made up, and sent() when it is known whether it arrived.
  void sending() { onItsWay_ = now_; }
  void sent(bool delivered) {
    if (!delivered) return;
    told_ = onItsWay_;
    everTold_ = true;
  }

 private:
  static constexpr uint32_t kDoorFirstMs = 5000;      // a door that opens this soon after the flap: no post
  static constexpr uint32_t kSameVisitMs = 60000;     // pushes closer together than this are one visit
  static constexpr uint32_t kDoorSettlesMs = 5000;    // a door that is shut shakes the flap
  static constexpr uint32_t kDoorForgottenMs = 600000;  // a door open for longer was left open: post counts again

  struct State {
    bool arrived = false, open = false;
    uint32_t visits = 0;
    bool operator==(const State& o) const { return arrived == o.arrived && open == o.open && visits == o.visits; }
  };

  // True if the flap moved only because somebody is at the door.
  bool fromTheDoor(uint32_t now) const {
    if (!hasDoor_ || !doorMoved_) return false;
    return now - doorMovedAt_ < (door_.isOpen() ? kDoorForgottenMs : kDoorSettlesMs);
  }

  ContactWatch flap_, door_;
  bool hasDoor_ = false, doorWasOpen_ = false, doorMoved_ = false;
  bool waiting_ = false, visited_ = false, everTold_ = false;
  uint32_t pushes_ = 0, doorOpens_ = 0;
  uint32_t doorMovedAt_ = 0, pushedAt_ = 0, waitingSince_ = 0;
  State now_, onItsWay_, told_;
};
