# alpha_nemri

A small walking robot kit for children: soft round shape, 9 motors, tricks, touch and phone control, and a simple way to write programs. It moves like the Petoi Bittle, but all parts were drawn from scratch. The head is a plain ball with no face.

![alpha_nemri](pictures/hero.png)

- **For the child:** [building guide with pictures and 6 small lessons](guide/building_guide.pdf). Plug and screw, no soldering.
- **For you, the maker:** this page.

**Nothing has been printed or built yet.** Movement was tested in a computer simulation with assumed motor flaws. The program was tested on a pretend board on the computer, not on a real one.

## Pictures

| Front | Side | Back |
|---|---|---|
| ![Front view](pictures/front.png) | ![Side view](pictures/side.png) | ![Back view](pictures/rear.png) |

**Tricks:** say hi, push-up, stretch, sit.

![Four tricks](pictures/tricks.png)

**Saying hi in the simulation,** at real speed. [Watch the full video](pictures/simulation.mp4).

![The robot saying hi in the simulation](pictures/say_hi.gif)

**Building it:**

| 1. Body | 2. Lower leg | 3. Power |
|---|---|---|
| ![Body and motors](guide/1_body.png) | ![Lower leg](guide/2_lower_leg.png) | ![Power set](guide/3_power.png) |

| 4. Legs | 5. Close it | Phone page |
|---|---|---|
| ![Putting on the legs](guide/4_legs.png) | ![Closing the robot](guide/5_close.png) | <img src="guide/phone.png" alt="Phone control page" width="200"> |

These are computer pictures. The robot has not been built yet.

## Compared with the real Bittle
| | Bittle / Bittle X | alpha_nemri |
|---|---|---|
| Motors | 9: two per leg + neck | Same |
| Layout | Knee motors on the lower legs, knees pointing back, round back cover, tail | Same, with soft round shapes |
| Size without tail | 190 x 153 x 107 mm (Bittle X, standing) | 152 x 125 x 147 mm, 173 long with tail |
| Weight | 256 to 353 g | About 515 g (calculated) |
| Walks | Walk, trot, crawl and more | Slow walk (standard) and trot |
| Tricks | 30 or more | 13 |
| Voice | Built in on Bittle X, no internet | **Extra pack**: 29 phrases, no internet |
| Touch, sounds, balance sensor | Yes | Yes |
| Programming | Blocks, Python, C++ | "My program" on the phone page: a list of steps with repeat. C++ for older ones |
| Phone | Petoi app | Its own page in the phone's browser. **The Petoi app does not work with it** |
| Typed commands | `ksit`, `kwkF`, `ktrL`, `m0 30` ... | The same short names for what it can do |
| Head | Dog face | **Plain ball, on purpose** |
| Springs in the legs | Yes | No. The slow walk does not need them |
| Jumps, flips, rolling over, getting up after a fall | Yes | **No.** These small motors are too weak for it |

## Start here
1. Buy **1 motor** and print `print/fit_tester.stl`.
2. Check that the motor and its one-arm horn drop into the tester. If not, measure them, change `cad/params.py` and run `cad/build.py`.
3. Only then buy the rest and print everything.

## Parts of one robot
Shop pages seen on 28 Dec 2026. Call before you travel.

| Part | Qty | Shop |
|---|---|---|
| MG90 motor, **180°, metal gears** | 9 | [Didactico](https://didactico.tn/produit/servomoteur-mg90-180-degres/), or [Souilah](https://souilah-electronique.tn/moteurs/141-servomoteur-mg90s.html), angle not stated |
| **ESP32-S3 N16R8** board | 1 | [Souilah](https://souilah-electronique.tn/accueil/2524-carte-de-developpement-esp32-wroom-s3-double-usb-c.html) |
| 18650 cell, **2000 mAh, EVE 20P** | 2 | [Didactico](https://didactico.tn/produit/pile-li-ion-18650/), choose 2000mAh |
| Holder for 2 cells | 1 | [Souilah](https://souilah-electronique.tn/prototypage/841-support-pile-2x-18650.html) |
| Battery protection board, 2S 8 A | 1 | [Souilah](https://souilah-electronique.tn/modules-et-capteurs/1076-carte-de-protection-bms-2s-8a-74v-84v-pour-batterie-lithium-18650-avec-protection-de-surcharge.html) |
| XL4015 converter, 5 A | 1 | [Souilah](https://souilah-electronique.tn/accueil/1261-module-xl4015-convertisseur-dc-dc-5a-75w-.html) |
| MPU-6050 balance sensor (GY-521) | 1 | [Souilah](https://souilah-electronique.tn/modules-et-capteurs/104-gy-521-mpu6050-module-accelerometre-et-gyroscope-3-axes.html) |
| TTP223B touch sensor | 2 | [Souilah](https://souilah-electronique.tn/modules-et-capteurs/100-capacitive-touch-sensor-ttp223b.html) |
| Passive buzzer | 1 | [Souilah](https://souilah-electronique.tn/modules-et-capteurs/789-buzzer-passif-5v.html) |
| Capacitor 1000 uF 16 V | 2 | [Souilah](https://souilah-electronique.tn/accueil/2091-condensateur-chimique-1000uf-16v.html) |
| Rocker switch KCD11 | 1 | [Souilah](https://souilah-electronique.tn/composants-electroniques/463-kcd11-interrupteur-on-off-1015mm-2pin-3a-250v-.html) |
| Fuse holder with wire + 5 A glass fuse | 1 | Souilah: [holder](https://souilah-electronique.tn/accueil/2617-porte-fusible-5x20-avec-fil.html), [fuse](https://souilah-electronique.tn/accueil/1723-528-fusibles-en-verre-rapide-250v-520mm.html) (choose 5 A) |
| JST-XH cable, 3 pins (charging plug) | 1 | [Souilah](https://souilah-electronique.tn/accueil/2364-cable-jst-xh-male-femelle-avec-cable-254mm-3-broches-20cm.html) |
| Perforated board, 4 x 6 cm | 1 | [Didactico](https://didactico.tn/produit/plaque-perforee-4x6-cm-double-face/) |
| Pin headers, 40 pins (motor plugs) | 1 | [Souilah](https://souilah-electronique.tn/connectiques/917-barrette-secable-tulipe-40-pines-mm-simple.html) |
| Socket strips, 40 pins (the ESP32 plugs in) | 2 | [Souilah](https://souilah-electronique.tn/connectiques/918-barrette-secable-40-pin-femelle-simple.html) |
| JST-XH cables, **4 pins** (sensor plugs) | 2 | Souilah, search "JST XH 4" |
| PLA, about 215 g with supports, three colours | | HobbyStart |
| Small things: wire, 3 resistors (100k, 47k, 100 ohm), 4 screws M3 x 8, zip ties, foam tape, strip of inner tube | | Any electronics or hardware shop |

**Also needed:** a 2S battery charger, for example the [IMAX B3](https://souilah-electronique.tn/energie/1106-chargeur-pour-batterie-lipo-2s-3s-imax-b3.html), and 2 spare motors.

**Voice pack:** one [INMP441 microphone](https://souilah-electronique.tn/accueil/2444-inmp441-module-microphone-omnidirectionnel-interface-i2c-compatible-esp32.html) and a socket for it. Set `HAS_MIC` to `true` in `config.h` before you upload.

Check before you buy:
- The motors are the **180°** version (a 360° one cannot hold a position) with metal gears.
- The ESP32-S3 says **N16R8**. The voice pack needs its extra memory.
- Real cells of a known make. Ones marked 10000 mAh or more are fake and may not give enough current.
- Largest sizes that fit: holder with cells 78 x 41 x 21.5 mm, protection board 42 x 17 x 4 mm, ESP32-S3 63 x 28 mm, converter 54 x 23 x 15 mm.

## Print
| File in `print` | Copies | Colour | Notes |
|---|---|---|---|
| `frame` | 1 | Light blue | **Supports** under the motor blocks and the neck |
| `head` | 1 | Light blue | Flat side down |
| `shin` | 4 | Light blue | Flat side down, small support under the peg |
| `cover` | 1 | White | Open side down, supports inside |
| `head_cap` | 1 | White | Ring down, support under the edge |
| `thigh` | 4 | White | Flat side down |
| `foot` | 4 | Orange | Supports, or a wide brim |
| `dot` | 8 | Orange | Flat side down |
| `tail` | 1 | Orange | Lies on its side, support under the ball |
| `deck` | 1 | Any | Not visible |
| `fit_tester` | 1 | Any | Print this first |

**All 4 upper legs are the same part, and all 4 lower legs too.** No left and right. Smooth sharp print edges with fine sandpaper before you pack them.

PLA, 0.2 mm layers, 3 walls, 20% fill.

## Wiring: you solder one set per kit, the child only plugs
Solder everything below into one "power set" on the deck, and test it. The child gets it finished.
Motor power goes from the converter to the perforated board, never through the ESP32.

    holder +  -> fuse 5 A -> protection board B+          holder -  -> B-
    the metal strip that joins the two cells -> protection board BM (middle)
    protection board P+ -> switch -> XL4015 in +          P-  -> XL4015 in -
    XL4015 out (set to 5.5 V) -> perforated board: 9 motor plugs + both capacitors -> ESP32 "5V" and "GND"
    after the switch -> 100k -> GPIO 1 -> 47k -> GND      (measures the battery)

    charging plug (3 pins, out through the hole at the back):  - = B-     middle = BM     + = B+ after the fuse

**On the perforated board:** two socket strips for the ESP32, 9 rows of 3 pins for the motors (signal, +5.5 V, GND), two 4-pin JST-XH sockets, the buzzer and the two capacitors. Write the numbers on the board, and **+** and **-**.

| Plug number | Motor | GPIO | | Plug number | Motor | GPIO |
|---|---|---|---|---|---|---|
| 1 | Front left hip | 4 | | 5 | Rear left hip | 15 |
| 2 | Front left knee | 5 | | 6 | Rear left knee | 16 |
| 3 | Front right hip | 6 | | 7 | Rear right hip | 17 |
| 4 | Front right knee | 7 | | 8 | Rear right knee | 18 |
| | | | | 9 | Neck | 10 |

| White 4-pin plug | Pin 1 | Pin 2 | Pin 3 | Pin 4 |
|---|---|---|---|---|
| **B** balance sensor | 3V3 | GND | SDA, GPIO 8 | SCL, GPIO 9 |
| **T** both touch sensors on one cable | 3V3 | GND | Front, GPIO 2 | Rear, GPIO 21 |

- **Keep this pin order.** If a child swaps B and T, nothing breaks, it just does not work until they are put right.
- **Only the charging plug has 3 pins.** So a child cannot put the battery voltage into a sensor socket.
- Buzzer: GPIO 14 through the 100 ohm resistor, other leg to GND.
- Voice pack: INMP441 SCK 12, WS 11, SD 13, power 3V3, L/R and GND to GND.
- **Set the converter to 5.5 V with a multimeter before connecting anything to it.** The battery's 8.4 V would destroy the motors.
- Join all GND wires together.
- Do not plug in USB while the battery is on.
- **Before connecting the holder, measure it:** about 7.4 V between + and -, and half of that at the middle. A cell put in the wrong way round destroys the protection board.
- Use two new cells of the same type, charged to the same voltage.
- Some protection boards give no power until they feel a charger once. If P+ and P- show 0 V, touch P- to B- with a wire for a second.
- **Compare the order of the 3 charging pins with the charger's 2S socket before the first charge.**

## Program
1. Open `firmware/alpha_nemri/alpha_nemri.ino` in the Arduino IDE. In the **Tools** menu choose: Board **ESP32S3 Dev Module**, USB CDC On Boot **Enabled**, Flash Size **16MB**, Partition Scheme **ESP SR 16M**, PSRAM **OPI PSRAM**. No extra libraries.
2. Upload. Open the Serial Monitor (115200) and press the reset button. Each robot makes **its own Wi-Fi name and password** and shows them there. Write them on a label for the owner.
3. On your phone, join that Wi-Fi and open `http://192.168.4.1`.

## Pack a kit
1. Solder and test the power set with 9 motors before you pack it.
2. Upload the program. Write the Wi-Fi name and password on a label on the robot's box.
3. Solder the cables to the balance sensor and to the two touch sensors.
4. Glue a strip of inner tube, 5 mm wide, into the groove of each foot.
5. Count the screws: 18 for the motors, 18 very small ones for the motor arms, 9 for the arm centres, 4 for the feet, 4 M3 x 8 for the cover. Add a few spare ones.
6. **Build one kit yourself with the child's guide** before you pack the next.

The build order is in the [building guide](guide/building_guide.pdf). To change it, edit `guide/guide.html` and print it to PDF from a browser. `guide/steps.py` and `guide/render_steps.py` draw the step pictures.

## Use it
- **My program** (phone page): add steps, choose the seconds and how often to repeat, press Run. The phone remembers the program. Any other button stops it.
- **Phone:** hold an arrow to walk. It stops when you let go or when the phone disconnects.
- **Voice pack (English):** "stand up", "sit down", "walk forward", "trot forward", "turn left", "stop moving", "say hello", "shake hands", "do some push ups", "look around", "start dancing", "go to sleep". The full list is in `voice.h`, where you can add your own. Walking by voice stops after 10 seconds.
- **Touch:** front ring = say hi. Rear ring = sit / stand. Hold a ring = sleep. When it is off, a tap wakes it.
- **Play alone:** it does a trick by itself every 12 to 22 seconds.
- **Typed (Serial Monitor):** `ksit`, `khi`, `kwkF`, `ktrF`, `m0 30`, `d`.
- It keeps its body level when the board under it tilts. It switches the motors off if it falls. When the battery is empty it lies down first.
- If the voice reacts to noise, set `WAKE_WORD` to `true` in `config.h`. Then say "Hi E S P" first.

## Charging (give this page to the owner)
1. Switch the robot off.
2. Put the 3-pin plug into the **2S** side of the IMAX B3 charger. Wait for the green light.
3. Stay in the room while it charges, on a table that cannot burn. Not for small children.
4. Stop using it if the battery gets hot, smells or swells.

## How it avoids jitter
- In the slow walk one foot moves at a time, and the body leans over the other three first.
- Every movement starts and stops softly. Joint speed is limited.
- The motors have their own steady 5.5 V supply with capacitors.
- The ESP32-S3 makes the motor signals itself in very fine steps (about 0.03°).

## Test results (simulation, 12 slightly different robots per line)
| Case | Fell | Speed | Body shake above 5 Hz | Tilt |
|---|---|---|---|---|
| **Slow walk** | 0 of 12 | 9 mm/s | **3.4 °/s** | 2.6° |
| Slow walk, worn motors | 0 of 12 | 9 mm/s | 3.4 °/s | 3.0° |
| Slow walk, fastest | 0 of 12 | 13 mm/s | 6.7 °/s | 3.7° |
| Slow walk, slippery floor | 0 of 12 | 11 mm/s | 2.8 °/s | 2.6° |
| Slow walk, turning on the spot | 0 of 24 | 3.7 °/s | 4.8 °/s | 4 to 5° |
| **Trot** | 0 of 12 | 43 mm/s | **23 °/s** | 3.7° |
| Trot, turning | 0 of 12 | 10 °/s | 16 °/s | 2.4° |
| 13 tricks, normal and worn motors | 0 of 624 | | 0.2 to 3 °/s | |
| Board under it tilts 8° | 0 of 48 | | 0.2 °/s | Body stays within 1.2° |

- **The trot is 5 times faster but shakes about 7 times more.** Use the slow walk when you want it smooth.
- Highest motor load: about 1.5 kg.cm. The shops state 2.0 to 2.2.
- Motor flaws, weights and floor grip are assumed. Bending plastic and loose screws are not simulated. The phone page shows the real shaking, so you can compare.
- How well it hears you next to running motors is **not tested**.

## Change something
| File | What it does |
|---|---|
| `cad/params.py`, `cad/build.py` | Sizes, and drawing the parts into `print` |
| `cad/check_fit.py` | Checks that no parts hit each other in any movement |
| `firmware/alpha_nemri/gait.h` | Walks and tricks. Each trick is a short list of poses |
| `firmware/alpha_nemri/voice.h` | Voice phrases |
| `simulation/test_gait.py`, `test_walk.py` | Test the movements. They run the same `gait.h` as the robot |
| `simulation/test_program.cpp` | Runs the whole program on a pretend board |
| `simulation/video.py`, `pictures/render.py` | Make the video and the pictures |

They need the libraries in `requirements.txt` (`pip install -r requirements.txt`) and `g++`. Use Python 3.12: the simulator did not install on 3.14.
`old_version_1.zip` is the first design (8 motors, square body). `old_version_3.zip` is the yellow and black one.

## Before you give it to a child
1. **Build one and use it for some weeks first.** Nothing here has been tested on a real robot.
2. **Safety rules matter most.** I have not checked which rules in Tunisia cover a teaching kit with Wi-Fi, a lithium battery and a charger. "Age 10 and older" is my suggestion, not an approval.
3. The legs can pinch fingers lightly, and nothing has been tested with real children. Watch the first children who build and use it, and change what does not work.
4. Give each owner: the robot, the charger, the charging page above and the Wi-Fi label.

## Petoi and Bittle
This is an independent project, not made or approved by Petoi. Petoi and Bittle are Petoi's names, used here only to compare. All parts were drawn from scratch.
**Do not add a sliding battery box:** Petoi has a patent on it ([US 12,459,586](https://patents.google.com/patent/US20230072465A1/en)). The battery here is fixed inside a closed frame.
