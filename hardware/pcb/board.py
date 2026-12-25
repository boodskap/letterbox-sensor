"""Letterbox sensor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("letterbox_sensor", "Letterbox sensor board",
          outline=[(-32.0, 41.7), (32.0, 41.7), (32.0, 70.2), (-32.0, 70.2)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in letterbox_sensor.ino: D7 flap contact, D6 door contact, both to GND.",
                 "The XIAO's own pull-ups hold D6 and D7 high while a contact is open."])
b.core(xiao=(3.9, 57.0), wio=(22.5, 57.0), rot=0, d0=None, d6="DOOR", d7="FLAP")
b.battery(plug=(-29.2, 48.0), fet=(19.0, 64.2), res=(23.8, 64.2))
b.radio_caps(c10u=(19.0, 60.4), c100n=(23.8, 60.4))
B = "Flap contact"
b.jst("J2", "XH", 2, "FLAP", {1: "FLAP_IN", 2: "GND"}, (-28.4, 62.4), 0, None, B)
b.res("R2", "1k", {1: "FLAP", 2: "FLAP_IN"}, (-27.0, 56.4), 0, block=B)
B = "Door contact (optional)"
b.jst("J3", "XH", 2, "DOOR", {1: "DOOR_IN", 2: "GND"}, (-13.6, 62.4), 0, None, B)
b.res("R3", "1k", {1: "DOOR", 2: "DOOR_IN"}, (-12.2, 56.4), 0, block=B)
run(b)
