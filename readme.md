# 🎄 Christmas Tree Lights

A programmable lighting installation for an outdoor Christmas tree, built on three Arduino Nano controllers and WS2812B addressable RGB LEDs. LED boards, an illuminated star and a running-light strip each have their own controller and their own animation, so the tree is never static.

![System schematic](schematic.png)

## How it works

The system is split into three independent sections. Each Arduino runs its own sketch, and there is no data link between them: if one section fails, the others keep running.

| Section | Controller | Data pin | Sketch | What it does |
|---|---|---|---|---|
| LED boards (M1–M7) | U1 · Arduino Nano | D4–D10 | `NY_led_boards.ino` | Cycles through five effects on a timer |
| Red star (M8) | U2 · Arduino Nano | D6 | `NY_red_star.ino` | Fills red, sparkles, slowly fades out |
| Running-light strip (M9) | U3 · Arduino Nano | D8 | `NY_runing_lights.ino` | Sends a coloured comet up the tree |

All three controllers and all LEDs are powered from a single 5 V / 10 A supply with a common ground.

## Lighting effects

**LED boards.** Each board switches between five modes on its own timer:

- **Colour cycle:** red, white, blue, yellow and purple in quick succession
- **White flash:** short bursts of white light
- **Running LED:** a pixel of random colour runs across the board, leaving a fading trail
- **Fire:** a flickering flame effect based on the classic Fire2012 algorithm with a heat palette
- **Red fade:** the board fills with red, then slowly dims to black

**Star.** The star lights up one LED at a time until it glows fully red. It then holds, comes alive with random white sparkles, and finally fades out with occasional glints before starting again.

**Running-light strip.** A random-coloured light travels along the strip with a long fading tail, pauses, and starts again in a new colour.

## Hardware

| Component | Qty | Notes |
|---|---|---|
| Arduino Nano (ATmega328P) | 3 | ESP32 also works; may need a 3.3 V → 5 V level shifter for the data line |
| WS2812B LED boards | 7 | Rings, round boards and matrices |
| WS2812B star | 1 | 120 LEDs |
| WS2812B addressable strip | 1 | 5 m |
| 5 V DC power supply | 1 | 10 A, switching |
| Electrolytic capacitor | 1 | 1000 µF / 10 V across the supply output |
| Resistors, 330 Ω | 9 | Optional, in series with each data line |
| Wire, solder, enclosure | — | |

## Wiring notes

- **Common ground.** All controllers, LEDs and the power supply share one ground.
- **Power injection.** The 5 m strip is fed with 5 V at 0 m, 2.5 m and 5 m to avoid voltage drop and colour shift toward the end.
- **Capacitor.** The 1000 µF capacitor at the supply terminals smooths current spikes when many LEDs switch at once.
- **Current budget.** A WS2812B pixel draws up to ~40 mA at full white. Brightness is limited in firmware to keep the total within the supply rating.

## Getting started

1. Install [Arduino IDE](https://www.arduino.cc/en/software) or VS Code with PlatformIO.
2. Install the [FastLED](https://github.com/FastLED/FastLED) library.
3. Open a sketch, select **Arduino Nano** as the board and the correct port.
   For older Nano clones, choose **ATmega328P (Old Bootloader)**.
4. Upload each sketch to its own controller.
5. Adjust `BRIGHTNESS`, LED counts and timings at the top of each sketch to match your build.

## Notes

- **Shared pattern on M5–M7.** To stay within the 2 KB of SRAM on the Arduino Nano, boards M5, M6 and M7 are driven from the same buffer and show the same animation. Reducing `NUM_LEDS_PER_STRIP` to the real LED count of each board frees enough memory to make all seven boards independent.
- **Star LED count.** The star has 120 physical LEDs, but the firmware declares 200. The extra pixels act as a delay, so the red glow stays on longer.

## Make it your own

Every effect lives in a few lines of code. Change colours, speeds and timings by hand, or describe a new pattern to an AI assistant and let it rewrite the effect for you.

## Project files

| File | Description |
|---|---|
| `NY_led_boards.ino` | Firmware for the seven LED boards |
| `NY_red_star.ino` | Firmware for the star |
| `NY_runing_lights.ino` | Firmware for the running-light strip |
| `schematic.png` | Full system schematic |
| `tree_installation_layout.png` | Placement of the boards, star and strip on the tree |
| `red_star_frame.png` | Star frame design |

---

Merry Christmas and Happy New Year! ✨
