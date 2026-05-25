# STM32L011FDemo

## Hardware

| Component | Detail |
|-----------|--------|
| MCU | STM32L011F4Px (Cortex-M0+, 16KB Flash, 2KB RAM) |
| Clock | HSI 16MHz → PLL → 24MHz |
| OLED | SSD1315 128×64, I2C1 (SCL=PA4, SDA=PA10), addr 0x3C |
| LED | PB1, push-pull output |
| Debug | SWD (PA13/PA14) |

## Features

### SSD1315 OLED Driver (`Core/Src/ssd1315.c`)

Framebuffer-free driver, all rendering writes directly to display RAM.

- **Text rendering**: 3 font sizes
  - 1x (6×8px) — `SSD1315_WriteString()`
  - 1.5x (9×12px) — `SSD1315_WriteStringMedium()`
  - 2x (12×16px) — `SSD1315_WriteStringLarge()`
- **Pixel-level offset**: `SSD1315_WriteStringOffset()` — sub-page vertical positioning (any pixel row)
- **Page buffer rendering**: `SSD1315_RenderStringBuf()` + `SSD1315_FlushPage()` — OR-merge multiple text items on shared pages, solving cross-page overlap artifacts
- **Drawing primitives**: `SSD1315_DrawHLine()`, `SSD1315_DrawVLine()`, `SSD1315_DrawRect()`
- **ASCII font**: 5×7 pixel, 95 printable characters (32–126), stored in Flash (~570B)

### UI Pages

Two pages alternate every 5 seconds:

**Main Display**
- Top (yellow zone): `12.3 mV` + `3.5V` (1x font)
- Center: `0 . 2 1` (2x large font)
- Pixel-line border

**Calibration Menu**
- Title: `Cal`
- 4 visible items with 10px line spacing (8px char + 2px gap)
- Cursor `>` indicator on selected item
- Data-driven: 5 altitude/PPO2 entries

| # | Range | PPO2 |
|---|-------|------|
| 1 | Sea Level | 0.21 |
| 2 | 300-800m | 0.20 |
| 3 | 800-1300 | 0.19 |
| 4 | 1300-1600 | 0.18 |
| 5 | 1600-2000 | 0.17 |

### LED

PB1 toggles on each UI page cycle (heartbeat indicator).

## Resource Usage (Debug build)

| Resource | Used | Total | % |
|----------|------|-------|---|
| Flash | 12,476 B | 16,384 B | 76.2% |
| RAM | 1,672 B | 2,048 B | 81.6% |

## Build

```bash
# Configure
cmake --preset Debug

# Build
cmake --build build/Debug

# Flash
arm-none-eabi-objcopy -O binary build/Debug/STM32L011FDemo.elf build/Debug/STM32L011FDemo.bin
st-flash write build/Debug/STM32L011FDemo.bin 0x8000000
```

## Toolchain

- `arm-none-eabi-gcc` (GCC ARM Embedded)
- CMake + Ninja
- `st-flash` for flashing via ST-Link
