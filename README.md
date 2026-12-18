# UCOG — Universal COG LCD Library

UCOG is a simple, efficient, **object-oriented C library** for **UC1701 / ST7565-class** monochrome COG LCDs (typically **128×64**). Drive one or more displays by creating a separate instance for each panel. The core is MCU-agnostic: use it on **Arduino**, **AVR**, **STM32**, or any platform where you can toggle a few GPIO pins.

## Features

- **Multiple display support**: control several LCDs by creating separate `uc1701_lcd_t` instances
- **Bit-bang SPI**: SCK, SDI, A0/CD, CS, RST — no hardware SPI required
- **Framebuffer graphics**: pixels, lines, rectangles, circles, bitmaps
- **Fonts**: English 5×7 / 8×8 / 8×16 / 16×16
- **Persian (Farsi) UTF-8**: contextual joining + right-to-left rendering
- **Easy integration**: Arduino library layout, AVR port, STM32 HAL port, or custom hooks
- **Runtime settings**: contrast, inverse, SEG/COM orientation, soft mirrors, column offset

## Compatible LCDs

| Controller | Status |
|------------|--------|
| **UC1701** | Primary target (verified) |
| **ST7565 / ST7565R** | Command-compatible — usually works |
| **NT7534** and similar clones | Often work with the same API |

| Resolution | Notes |
|------------|--------|
| **128×64** | Default framebuffer size |

**Verified hardware:** Varitronix **COG-VLF1412-13** · UC1701 (`/S8`) · 128×64  
Typical tune: `column_offset = 4`, `seg_reverse = 1`, `mirror_y = 1`, `contrast = 0x3F`

> Not intended for color TFTs (ILI9341, …) or I²C OLEDs that use a different command set (e.g. SSD1306-only stacks).

## Table of Contents

- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Installation](#installation)
- [Usage](#usage)
  - [Arduino](#arduino)
  - [STM32 HAL](#stm32-hal)
  - [Bare-metal AVR](#bare-metal-avr)
  - [Custom MCU](#custom-mcu)
  - [Persian text](#persian-text)
  - [Bitmaps](#bitmaps)
- [Configuration tips](#configuration-tips)
- [API Reference](#api-reference)
- [Project layout](#project-layout)
- [Contributing](#contributing)
- [License](#license)
- [Contact](#contact)

## Getting Started

### Prerequisites

- **Hardware**: microcontroller + UC1701/ST7565 (or compatible) COG LCD with serial pins (SCK, SDI, A0, CS, RST)
- **Software**: Arduino IDE, STM32CubeIDE, avr-gcc, or any C/C++ toolchain
- **Knowledge**: basic C (and HAL/Arduino GPIO if you use those ports)

### Installation

#### Arduino IDE

1. Clone or download this repository:
   ```bash
   git clone https://github.com/alixahedi/ucog.git
   ```
2. In Arduino IDE: **Sketch → Include Library → Add .ZIP Library…** (or copy the `ucog` folder into `Documents/Arduino/libraries/`).
3. Open **File → Examples → UCOG → Arduino_Hello**, set your pins, and upload.

```cpp
#include <ucog.h>
```

#### STM32 / AVR / other

1. Clone the repository into your project (or add it as a submodule).
2. Add `ucog/src` to your include path.
3. Compile sources under `ucog/src` (fonts, bitmaps, and the port you need).
4. Include the umbrella header:

```c
#include "ucog.h"
```

## Usage

### Arduino

```cpp
#include <ucog.h>

uc1701_lcd_t lcd;

void setup() {
    uc1701_lcd_config_t cfg;
    uc1701_lcd_config_defaults(&cfg);
    uc1701_port_arduino(&cfg.port);

    /* Arduino pin numbers (port pointer unused) */
    cfg.bus.sck.pin = 13;
    cfg.bus.sdi.pin = 11;
    cfg.bus.a0.pin  = 9;
    cfg.bus.cs.pin  = 10;
    cfg.bus.rst.pin = 8;

    cfg.display.column_offset = 4;
    cfg.display.seg_reverse   = 1;
    cfg.display.mirror_y      = 1;
    cfg.display.contrast      = 0x3F;

    uc1701_lcd_init(&lcd, &cfg);
    uc1701_lcd_clear(&lcd, 0);
    uc1701_lcd_draw_string_2x(&lcd, 8, 20, "Hello!", 1);
    uc1701_lcd_update(&lcd);
}

void loop() { }
```

### STM32 HAL

```c
#include "ucog.h"
#include "port/stm32_hal/uc1701_port_stm32.h"

uc1701_lcd_t lcd;

void init_lcd(void) {
    uc1701_lcd_config_t cfg;
    uc1701_lcd_config_defaults(&cfg);
    uc1701_port_stm32_hal(&cfg.port);

    cfg.bus.sck.port = GPIOB; cfg.bus.sck.pin = GPIO_PIN_12;
    cfg.bus.sdi.port = GPIOB; cfg.bus.sdi.pin = GPIO_PIN_13;
    cfg.bus.a0.port  = GPIOB; cfg.bus.a0.pin  = GPIO_PIN_3;
    cfg.bus.cs.port  = GPIOC; cfg.bus.cs.pin  = GPIO_PIN_12;
    cfg.bus.rst.port = GPIOD; cfg.bus.rst.pin = GPIO_PIN_2;

    cfg.display.column_offset = 4;
    cfg.display.seg_reverse   = 1;
    cfg.display.mirror_y      = 1;

    uc1701_lcd_init(&lcd, &cfg);
    uc1701_lcd_clear(&lcd, 0);
    uc1701_lcd_draw_string(&lcd, 0, 0, "STM32 UCOG", 1);
    uc1701_lcd_update(&lcd);
}
```

### Bare-metal AVR

```c
#include "ucog.h"
#include "port/avr/uc1701_port_avr.h"

uc1701_lcd_config_defaults(&cfg);
uc1701_port_avr(&cfg.port);

cfg.bus.sck.port = (void *)&PORTB; cfg.bus.sck.pin = 5; /* bit index */
cfg.bus.sdi.port = (void *)&PORTB; cfg.bus.sdi.pin = 3;
/* … A0, CS, RST … */

uc1701_lcd_init(&lcd, &cfg);
```

### Custom MCU

Implement three hooks — the core never includes Arduino, AVR, or STM32 headers:

```c
cfg.port.pin_write       = my_pin_write;   /* (void *port, uint16_t pin, int level) */
cfg.port.pin_init_output = my_pin_init;
cfg.port.delay_ms        = my_delay_ms;
```

### Persian text

```c
#include "ucog.h"

uc1701_lcd_draw_string_fa_ex(&lcd, &uc1701_fa_font_16x16,
                             0, 20, u8"سلام دنیا", 1);
uc1701_lcd_update(&lcd);
```

### Bitmaps

```c
#include "ucog.h"

uc1701_lcd_draw_bitmap(&lcd, 10, 40, &bmp_fa_salam_donya, 1);
uc1701_lcd_draw_bitmap_scaled(&lcd, 4, 4, &bmp_checker_16x16, 2, 2, 1);
uc1701_lcd_update(&lcd);
```

> Always draw into the framebuffer, then call **`uc1701_lcd_update()`** to flush to the glass.

## Configuration tips

| Symptom | What to try |
|---------|-------------|
| Image shifted left/right | `column_offset` → `0` or `4` |
| Mirrored / upside down | Toggle `seg_reverse`, `com_reverse`, or `mirror_x` / `mirror_y` |
| Too faint / too dark | `contrast` (`0x00`…`0x3F`), `resistor_ratio` (`0x20`…`0x27`) |
| Noise / no update | Increase `spi_halfperiod_loops`; check CS and A0 wiring |

## API Reference

### Types

- **`uc1701_lcd_t`** — display object (includes framebuffer)
- **`uc1701_lcd_config_t`** — bus pins, display geometry/settings, port hooks
- **`uc1701_port_t`** — platform GPIO + delay callbacks
- **`uc1701_font_t`** / **`uc1701_fa_font_t`** — English / Persian fonts
- **`uc1701_bitmap_t`** — monochrome bitmap descriptor

### Lifecycle

**Fill default config**
```c
void uc1701_lcd_config_defaults(uc1701_lcd_config_t *cfg);
```

**Initialize the LCD**
```c
uc1701_status_t uc1701_lcd_init(uc1701_lcd_t *lcd, const uc1701_lcd_config_t *cfg);
```

**Flush framebuffer to the panel**
```c
uc1701_status_t uc1701_lcd_update(uc1701_lcd_t *lcd);
```

**Contrast / inverse / orientation / mirrors / column offset**
```c
uc1701_status_t uc1701_lcd_set_contrast(uc1701_lcd_t *lcd, uint8_t contrast);
uc1701_status_t uc1701_lcd_set_inverse(uc1701_lcd_t *lcd, uint8_t on);
uc1701_status_t uc1701_lcd_set_orientation(uc1701_lcd_t *lcd, uint8_t seg_reverse, uint8_t com_reverse);
uc1701_status_t uc1701_lcd_set_mirrors(uc1701_lcd_t *lcd, uint8_t mirror_x, uint8_t mirror_y);
uc1701_status_t uc1701_lcd_set_column_offset(uc1701_lcd_t *lcd, uint8_t offset);
```

### Drawing

```c
void uc1701_lcd_clear(uc1701_lcd_t *lcd, uint8_t color);
void uc1701_lcd_set_pixel(uc1701_lcd_t *lcd, int16_t x, int16_t y, uint8_t color);
void uc1701_lcd_draw_line(...);
void uc1701_lcd_draw_rect(...);
void uc1701_lcd_fill_rect(...);
void uc1701_lcd_draw_circle(...);
void uc1701_lcd_fill_circle(...);
void uc1701_lcd_draw_string(uc1701_lcd_t *lcd, int16_t x, int16_t y, const char *s, uint8_t color);
void uc1701_lcd_draw_string_2x(...);
void uc1701_lcd_draw_text(uc1701_lcd_t *lcd, const uc1701_font_t *font, int16_t x, int16_t y, const char *s, uint8_t color);
```

### Persian & bitmaps

```c
int16_t uc1701_lcd_draw_string_fa(uc1701_lcd_t *lcd, int16_t x, int16_t y, const char *utf8, uint8_t color);
int16_t uc1701_lcd_draw_string_fa_ex(uc1701_lcd_t *lcd, const uc1701_fa_font_t *font, int16_t x, int16_t y, const char *utf8, uint8_t color);
void uc1701_lcd_draw_bitmap(uc1701_lcd_t *lcd, int16_t x, int16_t y, const uc1701_bitmap_t *bmp, uint8_t color);
void uc1701_lcd_draw_bitmap_scaled(...);
```

### Ports

```c
void uc1701_port_arduino(uc1701_port_t *port);
void uc1701_port_avr(uc1701_port_t *port);
void uc1701_port_stm32_hal(uc1701_port_t *port);
```

## Project layout

```
ucog/
├── library.properties       # Arduino Library Manager
├── keywords.txt
├── LICENSE
├── THIRD_PARTY.md
├── examples/
│   ├── Arduino_Hello/
│   ├── AVR_Hello/
│   └── STM32_Hello/
└── src/
    ├── ucog.h               # umbrella include
    ├── uc1701_*.c / .h      # core driver
    ├── fonts/ · bitmaps/
    └── port/
        ├── arduino/
        ├── avr/
        └── stm32_hal/
```

## Contributing

Contributions are welcome! Please fork this repository and submit a pull request for any improvements.

1. Fork the Project  
2. Create your Feature Branch (`git checkout -b feature/NewFeature`)  
3. Commit your Changes (`git commit -m 'Add NewFeature'`)  
4. Push to the Branch (`git push origin feature/NewFeature`)  
5. Open a Pull Request  

If you confirm another module (part number + controller + working offset/SEG/COM), please open an issue so the compatibility table can grow.

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

Third-party glyph notices: [THIRD_PARTY.md](THIRD_PARTY.md).

## Contact

For questions or suggestions, feel free to reach out via email:  
Alixahedi@gmail.com
# UCOG
