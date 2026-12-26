# Letterbox Sensor

A battery sensor for a letterbox that you can print and build yourself. It tells you when post arrives, and stops when somebody has taken it out.

| In a metal letterbox, with the antenna below it | The cable holes, each with its name |
|---|---|
| ![An open red letterbox with the sensor on its inner side wall, a magnet on the door and the antenna pod underneath](docs/images/in_the_letterbox.png) | ![The underside of the case with holes named ANT, DOOR and FLAP](docs/images/cable_holes.png) |

The case is 83 × 75 × 24 mm, plus 1.4 mm at the battery latch, and stays inside the letterbox.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Tells you when post arrives,** normally within about ten seconds after the flap was pushed.
- **Knows when the box was emptied,** from a second contact at the door. Taking the post out is not counted as new post.
- **Counts the visits.** Several letters within a minute are one visit.
- **Runs for about a year on one charge.** The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Works in a metal box too,** where only the antenna goes outside.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  F[Flap: post goes in] --> S[Letterbox sensor]
  D[Door: post is taken out] --> S
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Will it fit your letterbox?

| Your box | What to do |
|---|---|
| A flap for the post and a door to empty it | Fit both contacts, FLAP and DOOR |
| One lid for both | Fit only the FLAP contact, on the lid. The sensor cannot tell you from the postman then: every opening says that something arrived, and that ends by itself after an hour |
| An open slot without a flap | It needs a light flap that hangs behind the slot. This repository has none |
| Plastic or wood | Everything goes inside, as high up as you like |
| Metal | Metal blocks the radio, so the antenna goes under the box in the printed [antenna pod](#metal-letterbox) |

The sensor sits inside because it is dry and dark there. That is also why it has no solar panel. The box has to keep rain off it.

## How it fits together

![Cutaway of a metal letterbox with the sensor on its side wall, contacts at the flap and the door, and the antenna pod underneath](docs/images/cutaway.png)

![Exploded view of the letterbox sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. In the cutaway, the lid and the battery pack's shell are taken off. The cables, the antenna and the spring contacts are not drawn.

## Parts and cost

About **₹2,330** for one hand-wired sensor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| 2 × MC-38 door contact with magnet, ₹32 each ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)) | 64 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| 2 × resistor 1 kΩ | 4 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| To fix the case with screws: 2 pan head 4 mm and 2 countersunk 3.5 mm (in a metal box M4 and M3, with nuts) | 20 (est.) |
| About 80 g of filament | 90 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

For a metal box, add outdoor silicone sealant. If the antenna cable is too short, also add a U.FL extension cable.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and the antenna before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt), `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt), and `antenna_w` and `antenna_l` in [`antenna_pod.part.txt`](hardware/source/antenna_pod.part.txt). The pod has room for an antenna of 14 × 60 mm. The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Print the antenna pod in ASA if you can, since it stands sunlight better. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because a letterbox in the sun gets hot and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `antenna_pod.stl` | 1, only for a metal box |
| `contact_riser_5mm.stl` | 2 for each contact on a steel box, or where the magnet lies deeper than its contact |

> The case, the pack's shell and its cover changed on 25 December 2026, 23:00 India time. If you have older files, do not print them. Print one battery pack first and try its latch.

In a simulation of PETG parts at 40 °C, the case held a 20 N pull (about 2 kg) at its lid with a safety factor of 8 when all four screws are in. The latch, its slot, the tabs and the pack's cover held the same pull with factors of 2.3 to 2.9. These are estimates, not tests of printed parts, and a box in the sun can get hotter.

[`letterbox_sensor_plate_petg.3mf`](hardware/letterbox_sensor_plate_petg.3mf) holds all of them except the pod, with two risers. The pod is in [`antenna_pod_asa.3mf`](hardware/antenna_pod_asa.3mf). [`letterbox_sensor.step`](hardware/letterbox_sensor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| FLAP contact, one wire | D7 through 1 kΩ |
| DOOR contact, one wire | D6 through 1 kΩ |
| Both contacts, other wire | GND |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

Each contact has to be closed while its magnet is near. Sellers call this type normally closed (NC) or normally open (NO), so check yours with a meter: it should beep with the magnet beside it, and be silent without.

For a box with one lid, leave the DOOR contact out and D6 free. The sensor finds out by itself whether there is one.

## Circuit board

The pictures of the board are [at the top of this page](#letterbox-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It also adds protection against a battery plugged in the wrong way round, and two capacitors at the radio's supply.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/letterbox_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Order it** with [`letterbox_sensor_gerbers.zip`](hardware/pcb/fabrication/letterbox_sensor_gerbers.zip): 2 layers, 1.6 mm thick, lead-free finish, 64 × 28.5 mm. The [parts list](hardware/pcb/fabrication/letterbox_sensor_parts_list.csv) and the [placement file](hardware/pcb/fabrication/letterbox_sensor_placement.csv) are for a maker who also fits the small parts. Fill in the shop's part numbers yourself, because we have not checked any. The [schematic](hardware/pcb/fabrication/letterbox_sensor_schematic.pdf) shows the circuit, and the folder [`hardware/pcb`](hardware/pcb) opens in KiCad 9.

| Plug on the board | For |
|---|---|
| BATTERY (JST PH, 2 pins) | Wires from the case's half of the spring contacts, + and − as marked |
| FLAP (JST XH, 2 pins) | Flap contact, either way round |
| DOOR (JST XH, 2 pins) | Door contact, either way round. Leave it empty for a box with one lid |

FLAP and DOOR have the same plug, so mark the cables.

1. Solder the small parts, or let the board's maker do it, and then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, pointing straight down. Put the XIAO on with these wires through the two inner holes, + to +. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB only at first, without the battery, and load the program. Then unplug USB, check the battery plug's + and − with a meter, and plug it in.
6. In the case, put the two wall screws at the ends of the bay in first. Then fix the board on its three posts with **M2 × 5 mm** screws. Longer ones can come through the floor. Cut the soldered pins under the board to 2 mm or less.

Measure your radio kit before you order. The height of the radio board's sockets (8.5 mm assumed), the thickness of both boards (1.2 mm) and the length of the pins are our estimates. In the 3D model the board fits the case with these sizes. The pictures of the radio boards are simplified.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/letterbox_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case with the radio in place](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring the cables of the door contacts in through the holes FLAP and DOOR, with a cable tie round each on the inside so that it cannot be pulled out.
3. Solder everything as in the wiring diagram, insulate every joint, and stick in the radio between the posts. With the [circuit board](#circuit-board), plug the cables in instead. In a plastic or wooden box, keep the antenna in the case, flat along a side wall and away from the battery. Screw on the lid.
4. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
5. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
6. Put the pack's two tabs into the slots, and press the other end down until it clicks.

### Fitting it in the letterbox

![Inside of the letterbox's front: one contact below the flap with its magnet on the flap, one beside the door](docs/images/behind_the_front.png)

1. Stick the case to a side wall inside, with the cable holes **down**, clear of the slot, of falling letters and of the floor, where water collects. Use strong mounting tape, or **all four** screws: two behind the pack (4.5 mm holes, 32 mm apart), and two countersunk ones at the ends of the electronics bay (4 mm holes, 71.6 mm apart). Put these two in before the electronics. With only the two behind the pack, a pull at the lid can crack the floor.
2. **Flap:** stick the magnet on the inside of the flap, near its moving edge. Stick the wired half on the box beside it, about 5 mm away with the flap shut. The flap must still shut by itself, and letters must not catch on either half.
3. **Door:** stick the magnet on the inside of the door near its free edge, and the wired half on the frame beside it.
4. Lead the cables along the walls and tape them down, so that nobody pulls on them with the post. The cables are usually 30 cm long. Solder on more if you need it.
5. Shut the door, push the flap, and look at the receiver's page. Then open and shut the door and look again.

Sellers state that the contacts work up to 15 to 25 mm from their magnet. A steel box shortens that a lot, so put a printed riser under both halves there.

### Metal letterbox

1. Drill a 6 mm hole in the box's bottom, away from the post and near enough for the antenna's cable. Smooth its edge and line it with a piece of tube or heat-shrink, so that it cannot cut the cable.
2. Drill through the thin round spot named ANT in the case (4.5 mm), and lead the antenna's cable out there and through the hole in the box.
3. Fix the antenna inside the pod with foam tape, as far from the flange as it goes. Do not cover the small drain hole at the tip.
4. Fix the pod under the box with outdoor mounting tape, and with two M3 screws or rivets if people can knock against it. Run silicone round the flange, and close the gap around the cable.
5. **Never let the radio send without its antenna.** Take the battery pack out before you unplug it.

If the box stands on a post or a wall, use its shaded side instead. The pod then points sideways, so drill a second 2.5 mm drain hole at its lowest place. Do not put the pod on top.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports when post arrives and when the door opens or shuts, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `arrived` | whether there is post. The receiver warns when this says yes. It turns to no when the door is opened |
| `open` | whether the door is open. Missing without a DOOR contact |
| `count` | visits with post since the battery pack was put in |
| `battery_mv`, `battery_low` | its battery |

### What counts as post

- A push on the flap counts after five seconds. If the door opens before that, it was the owner.
- Pushes less than a minute apart are one visit.
- While the door is open, and for five seconds after it shuts, the flap is ignored. If the door stays open for more than ten minutes, post counts again.

These times are at the end of [`post_watch.h`](firmware/letterbox_sensor/post_watch.h).

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `hold_min` | 60 | Without a DOOR contact only: minutes until `arrived` turns to no by itself |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"hold_min": 30}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. A letterbox seldom needs more, but a report can be some minutes late if there were several shortly before.

## Battery

**Expected life: about 16 months with a few visits a day.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping, and looking at the contacts ten times a second | 1.1 |
| 24 hourly reports | 0.25 |
| 10 more reports | 0.1 |
| **Together** | **about 3** |

Sums like these tend to be hopeful, and heat and a weak radio link shorten the life, so expect less until you have measured it. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The sensor stays in the letterbox.
2. Take the pack indoors and plug a standard USB cable and charger into it. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The sensor does not work while the pack is out, and forgets then whether there was post. `count` starts again at 0. A second pack makes this short. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - **Heat:** a metal letterbox in full sun can get hotter than a lithium cell may be, which is usually 60 °C in use and 45 °C while charging. Check your cell's data sheet. Use a shaded box, and measure inside it on a hot day before you leave the sensor there.
> - Never charge the pack in the letterbox. Charge it indoors where you can see it, on a hard surface. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented, wet or unprotected cell.

## Limits

- **It watches the flap, not the letters.** A child or the wind can move the flap too. Post that is pushed through without letting the flap shut counts once, and a parcel left beside the box not at all.
- **A thick letter that keeps the flap open** hides the next ones until somebody takes it out.
- **Very quick pushes.** It looks ten times a second. A push shorter than about 0.15 seconds can be missed, and so can one during the few seconds of a report.
- **Not waterproof.** The case has open cable holes. Rain that gets into the letterbox can spoil it.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when each visit happened.
- **Not a lock or an alarm.** It does not notice theft for certain.
- **Privacy.** The times can show when people are at home. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the letterbox sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 220 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the wiring, the circuit board, the radio range from a metal box, the antenna in its pod, the battery life, how near the magnets have to be on steel, and heat, rain and insects over the years.

**What to improve**

- One circuit board with its own certified radio module, in place of the two bought radio boards, with the charger on it, in a sealed case with cable glands.
- An antenna made for outdoors, tuned in its pod under a metal plate.
- A cell for high temperatures, or a non-rechargeable lithium battery made for outdoor meters, and a charger with a temperature sensor.
- Waking on the contacts, in place of looking ten times a second.
- A sensor that sees the letters themselves, such as an infrared or distance sensor, for boxes with an open slot.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Software updates by radio or Bluetooth, and a test jig for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Water and dust | IEC 60529, the IP code |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |

In some countries the postal service has rules about letterboxes. Ask before you change one that is not yours.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/letterbox_sensor`](firmware/letterbox_sensor) | The program. `post_watch.h` tells post from emptying the box. `contact_watch.h` watches one contact and comes from the [door sensor](https://github.com/boodskap/door-sensor). `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad files, `fabrication` for the maker, and `board.py`, which the board was first made from |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source`. The files `example_…`, `in_use`, `cutaway` and `…_picture.json` are only for the pictures |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
