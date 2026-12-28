# alpha_nemri: design

Version 4, 28 Dec 2026: a kit for children (last section). Version 3, same day: simpler parts. Version 2, same day. The first version was not enough like Bittle: "should be like bittle robot in everything".

## What and why
Our own Bittle: same layout, joints, tricks and ways to control it, with three rules of our own.
- The head must not look like a living creature: a plain ball, same all around, no eyes, mouth, nose or ears.
- Built from parts available in Tunisia.
- Moves slowly, without jitter. The slow walk is the standard; the trot is an option.

Not goals: jumps, flips, rolling over, the Petoi app, copying Petoi's part files (they show no licence).

## What changed from version 1
| | Version 1 | Version 2 |
|---|---|---|
| Motors | 8 | 9, with a turning neck |
| Knee motor | In the thigh | On the lower leg, like Bittle |
| Body | Square box | Slim yellow frame, round black cover, tail |
| Movements | Slow walk, sit, stand | + trot, 13 tricks, keeping level |
| Control | Phone | + voice, touch, typed commands, sounds |
| Board | ESP32 | ESP32-S3 N16R8 |

## The how
- **ESP32-S3 and INMP441 microphone:** recognise English phrases without internet. Speech in the phone's browser needs internet.
- **Motor signals:** from the chip's motor hardware (MCPWM). The usual way (LEDC) has only 8 outputs on this chip and coarser steps.
- **Tricks:** a list of body poses. The feet stay where they are and the code works out the joints, so nothing slips. Every change starts and stops softly.
- **Neck:** the motor lies lengthwise so the front stays slim and closed.
- **Same code everywhere:** the simulator and the computer test run the same files as the robot.
- **Springs:** left out. They would add parts and wobble, and the slow walk has no hard landings.

## Version 3: simpler parts
- **Battery:** two 18650 cells, holder and protection board instead of a LiPo, alarm and adapter. About 20 g heavier; all simulations were run again.
- **Kept:** voice, touch, balance, 9 metal-gear motors. Plastic-gear motors wear out sooner.
- **Charging:** through a 3-pin plug at the back. The cells stay in the robot, because a cell put back the wrong way round would break it.
- **Battery holder is fixed,** never sliding: a sliding battery box is what Petoi's patent claims.
- **Every robot makes its own Wi-Fi name and password,** so two robots in one room do not mix.

## Version 4: a kit for children
"didnt like its shape, because it will be educative kit for children". Three looks were drawn (`pictures/kids_looks.png`): A soft and round, B building bricks, C see inside. **A was chosen.**
- **Shape:** round back, ball head, ball feet, no sharp corners, light blue, white and orange. Motors, battery and boards stay in the same places.
- **Easy to build:** 4 equal upper legs and 4 equal lower legs. Orange dots hide the screws.
- **No soldering for the child:** the maker solders one power set. Plug types keep battery voltage away from the sensors.
- **Voice became an extra pack,** so the basic kit stays simple.
- **"My program"** on the phone page: steps, seconds, repeat, run. It uses the same commands as the buttons.
- **Walk:** the robot is about 50 g heavier and its weight sits further forward. The slow walk now moves the body 3 mm forward, the trot has lower steps, and tricks with a lifted paw lean 4 mm further back. Before that, "shake hands" tipped over sideways with worn motors.

