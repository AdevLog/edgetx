# EdgeTX Pocket: LED status colours and animations

[繁體中文](README.md) | **English**

**Read the LED instead of the screen: link state, signal quality and warning type each have their own colour.**
This is a personal modification of [EdgeTX](https://github.com/EdgeTX/edgetx) **v2.12.6**, for the **RadioMaster Pocket** only.

| Boot | Shutdown | Warning |
|:---:|:---:|:---:|
| ![Boot animation](docs/pocket/startup.gif) | ![Shutdown animation](docs/pocket/shutdown.gif) | ![Warning icon](docs/pocket/warning.png) |

<sub>Simulated screens, not photos of the radio. The speech bubble says "goodbye" in Chinese.</sub>

## What is different from official EdgeTX

| | Official 2.12.6 | This fork |
|---|---|---|
| Link state | LED does not change | Separate colours for linked, low signal, critical signal and link lost |
| Warnings | Always red | Four colours: throttle, switch, general alert, shutdown |
| Boot screen | Star logo | EDGE▶TX with a small running Claude |
| Shutdown screen | Sleeping face | A small Claude waving goodbye |
| Warning icon | Hand | Diamond with an exclamation mark |
| Mixer, RF, ELRS | | **Unchanged** |

## LED colours

| LED | Normal use | While a warning is on screen |
|---|---|---|
| 🔵 Blue | Booting | |
| ⚪ White | Idle, not linked yet | |
| 🟡 Yellow | **Linked, signal OK** | |
| 🩵 Cyan | Signal low | Shutdown confirmation |
| 🔴 Red | Signal critical | Throttle not idle |
| 🟣 Magenta | Link lost | General alert |
| 🟢 Green | | Switch in the wrong position |
| ⚫ Off | Powered off | |

- A warning colour takes priority over the link state.
- The colour changes at once when the signal gets worse. It changes back only after the signal has been better for 1 second.
- The low and critical thresholds come from the telemetry alarm settings of the model.

> [!WARNING]
> **Green does not mean the same as in official EdgeTX.** There, green means ready. Here, green means a switch is in the wrong position.

## Installation

> [!IMPORTANT]
> Flash this on a RadioMaster Pocket only. Remove the propellers before the first test. This is a personal project, so use it at your own risk.

1. Back up the whole SD card.
2. Use [EdgeTX Buddy](https://buddy.edgetx.org) to update the radio to official **v2.12.6**, and check that everything works.
3. Download the `.bin` from [Releases](https://github.com/AdevLog/edgetx/releases) and copy it to the `FIRMWARE` folder on the SD card. Then power off and unplug USB.
4. Push the two trim buttons beside the power button inward and hold them, then hold the power button too. After a few seconds, **release everything** and the menu appears.
5. Choose **Write Firmware**, select the file, and long-press to confirm.

**Going back to official EdgeTX:** flash official v2.12.6 again with EdgeTX Buddy. Models and settings stay on the SD card.

## Status

| Item | Status |
|---|---|
| Colours for idle, linked, link lost, throttle warning and shutdown | Tested on the radio |
| Colours for general alert, switch position, low signal and critical signal | Not tested on the radio yet |
| Shutdown animation, warning icon | Tested on the radio |
| Boot animation | **Known issue:** may end early, in under 1 second. Does not affect operation |
| Real flight | Not tested yet |

Only about 1 KB of the 512 KB firmware space is left, so new features need space to be freed first.

## Change the colours yourself

1. Fork this repository and enable Actions in your fork.
2. Edit [`radio/src/status_led_colors.h`](radio/src/status_led_colors.h). It is the only file you need to change. Each LED channel is either on or off, so each part of the RGB value must be `00` or `FF`.
3. Push to the `pocket-custom` branch. GitHub Actions builds the firmware, and you can download `firmware-pocket` from the Artifacts of that run.

<details>
<summary><b>Changed files</b></summary>

All paths are under `radio/src/`. Full diff: [v2.12.6...pocket-custom](https://github.com/AdevLog/edgetx/compare/v2.12.6...pocket-custom)

| File | Purpose |
|---|---|
| `status_led_colors.h` | Table of states and colours |
| `status_led.cpp`, `status_led.h` | Works out the state and its priority |
| `edgetx.h`, `edgetx.cpp`, `switches.cpp` | Mark the type of warning and update the LED regularly |
| `telemetry/telemetry.cpp` | Clears the link history on model change or telemetry reset |
| `boards/generic_stm32/led_driver.cpp`, `targets/taranis/board.cpp`, `board.h` | Drive mixed colours |
| `gui/128x64/claude.cpp`, `claude.h` | Draw the small Claude |
| `gui/128x64/splash.cpp`, `startup_shutdown.cpp`, `gui/common/stdlcd/splash.cpp` | Play the animations |
| `bitmaps/128x64/` | Boot, warning and goodbye images |

`.github/workflows/build_pocket.yml` is also new. It builds the Pocket firmware only.

</details>

<details>
<summary><b>Branches</b></summary>

| Branch | Content |
|---|---|
| `pocket-custom` | The changes in this fork, based on official v2.12.6 |
| Names starting with `claude/` | Working branches from development, can be ignored |
| `main`, `2.12` and the others | Copied from upstream, unchanged |

</details>

## Credits and license

- The firmware itself is the work of [EdgeTX](https://github.com/EdgeTX/edgetx) and its contributors. For general use, see the [EdgeTX manual](https://manual.edgetx.org).
- Licensed under the [GPL v2](LICENSE), the same as EdgeTX.
- Made by [AdevLog](https://github.com/AdevLog) in collaboration with [Claude](https://claude.com), Anthropic's AI. AdevLog is responsible for the requirements, design decisions and tests on the radio. Claude helped write the code and documentation.
- Please do not report problems with this fork to EdgeTX. This project is not affiliated with EdgeTX, RadioMaster or Anthropic.
