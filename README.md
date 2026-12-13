# ESP32-watch

## Description

Firmware for a DIY watch consisting of an ESP32 (XIAO ESP32-S3 Plus), ST7789 TFT-LCD screen and three buttons.
- Basic watch programs with screen interface for 3 horizontal buttons
  - Clock with time/date/weekday display, 12/24-hour time, NTP timeserver sync over WiFi, manual adjustment accounting for days in the month
  - Stopwatch with lap system
  - Timer
  - BLE HID media control (using https://github.com/HijelHub/HijelHID_BLEKeyboard)
- Serial shell interface for testing new programs and debugging
- Button input handling, interrupt driven with debouncing and state-based event generation
- Architecture: separation of dedicated subprograms, screens (which map button input to program control) and views (which render information passed to it by screens)
- Display API built on Adafruit GFX library, introducing bounding box and grid layout systems for positioning screen elements and dirty rectangle rendering to reduce flicker 
- Power management: light sleep on idle, deep sleep on shutdown, waking on button press

## Hardware setup

| Part | Notes |
| --- | --- |
| MCU | Seeed XIAO ESP32S3 Plus |
| Display | 240x240 TFT (ST7789) over SPI |
| Buttons | 3, active-low |

Pin map:

| Signal | GPIO | XIAO pin |
| --- | --- | --- |
| TFT SCL | 1 | D0 |
| TFT SDA | 2 | D1 |
| TFT RES | 3 | D2 |
| TFT DC | 4 | D3 |
| TFT CS | 5 | D4 |
| TFT BLK | 6 | D5 |
| Left | 9 | D10 |
| Center | 8 | D9 |
| Right | 7 | D8 |

If using a different board or pin configuration, the button pins must be RTC-capable GPIOs so they can wake the board from deep sleep.

## Dependencies

- [PlatformIO](https://platformio.org/)
- [pioarduino ESP32 platform](https://github.com/pioarduino/platform-espressif32)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit ST7735 Library](https://github.com/adafruit/Adafruit-ST7735-Library)
- [HijelHID_BLEKeyboard](https://github.com/HijelHub/HijelHID_BLEKeyboard)

## Usage

Build:

```sh
pio run -e seeed_xiao_esp32_s3_plus
```

Upload and monitor:

```sh
pio run -e seeed_xiao_esp32_s3_plus -t upload
pio device monitor -e seeed_xiao_esp32_s3_plus
```

### Makefile commands

```sh
make build    # compile
make upload   # compile + upload
make monitor  # serial monitor
make run      # upload + monitor
make clean    # clean build
make test     # run PlatformIO tests
```

## Modification

### Configuration

Adjust `include/other/config.hpp` based on your components (board, screen, buttons), pin wiring, timezone, WiFi credentials, string lengths and/or personal preference.

| Area | Settings | Purpose |
| --- | --- | --- |
| Display | `TFT_WIDTH`, `TFT_HEIGHT`, `TFT_ROTATION`, `TFT_BLK_DEFAULT_LEVEL`, `TILE_SIZE`, `MAX_PRINT_LINE_LENGTH`, `MAX_PRINT_TEXT_LENGTH` | Screen dimensions, orientation, default backlight level, dirty-tile size and screen text max length |
| Pins | `TFT_SCL`, `TFT_SDA`, `TFT_RES`, `TFT_DC`, `TFT_CS`, `TFT_BLK`, `BUTTONS` | SPI display wiring and button pins |
| Buttons | `BUTTON_ACTIVE_LOW`, `BUTTON_DEBOUNCE_MS`, `BUTTON_HOLD_MS`, `REPEAT_INTERVAL_MS` | Button active level and click/hold register time |
| WiFi | `WIFI_SSID`, `WIFI_PASSWORD`, `WIFI_TIMEOUT_MS`, `WIFI_RETRY_MS`, `WIFI_MAX_CLIENTS` | Network credentials for WiFi functions |
| Clock | `NTP_SERVER`, `TZ`, `MIN_YEAR`, `MAX_YEAR`, `DEFAULT_USE_24HR` | Preferred NTP timeserver, POSIX timezone, year range |
| BLE | `BLE_DEVICE_NAME`, `BLE_MANUFACTURER`, `BLE_BATTERY_LEVEL` | What the ESP32 shows as as a Bluetooth device |
| Limits | `MAX_SCREENS`, `MAX_PROGRAMS`, `STOPWATCH_MAX_LAPS`, `STOPWATCH_MAX_HOURS`, `TIMER_MAX_HOURS` | Static capacities |
| Serial | `SERIAL_BAUD`, `SHELL_LINE_MAX`, `SHELL_MAX_ARGS`, `SHELL_PROMPT` | Shell transport, command length limits and prompt symbol |
| Power | `IDLE_SLEEP_MS` | Time before idling (board turns screen off and enters light sleep) |
| Loop | `UPDATE_INTERVAL_MS` | Update interval for background WiFi/clock programs |

If using a different board from `seeed_xiao_esp32_s3_plus`, adjust the build target in `platformio.ini` (and `Makefile` if using it).

### Adding/modifying programs
Create a new program by implementing `public Program` and register it in `setup()` using `registerProgram()`.

### Adding/modifying screens and views
Create a new screen by implementing `public Screen` and register it in `setup()` using `registerScreen()`.
Optionally implement a separate "view" class to contain display logic (e.g. first-time background drawing in `init()`, redrawing specific areas only when data changes, etc.)

### Adding fonts
Use the [Adafruit GFX fontconvert](https://adafruit.github.io/Adafruit-GFX-Library/fontconvert/) web tool to convert a .ttf file into a header file. Place it in /fonts and optionally   add an entry in fonts.hpp.
