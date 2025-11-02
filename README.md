
# WS2812 LED Library

This is a library for controlling WS2812 LED strips, designed specifically for microcontrollers with STM32-style HAL libraries. The library uses SPI interface and DMA transfer to efficiently control LEDs.

## Language Selection

[👉让我们说中文](README_CN.md) | [👉Let’s Speak English](README.md)

## Features

- Object-oriented design using `WS2812_HandleTypeDef` structure to manage state
- Efficient data transmission through SPI and DMA
- Support for RGB color setting
- Built-in HSV to RGB color conversion function
- Support for multiple LED control

## Hardware Connection

The WS2812 LED needs to be connected to the controller via an SPI MOSI pin. The library uses the SPI interface to generate the strict timing signals required by WS2812.

## Usage

### 1. Initialization

```c
#include "ws2812.h"

WS2812_HandleTypeDef ws2812;

// Initialize the WS2812 library and bind to SPI handle
WS2812_Init(&ws2812, &hspi2);
```

### 2. Setting LED Colors

```c
// Set the first LED to red
WS2812_SetLED(&ws2812, 0, 255, 0, 0);

// Set the second LED to green
WS2812_SetLED(&ws2812, 1, 0, 255, 0);

// Set the third LED to blue
WS2812_SetLED(&ws2812, 2, 0, 0, 255);
```

### 3. Updating LED Display

```c
// Update LED display
WS2812_Update(&ws2812);
```

### 4. Using HSV Colors

```c
uint8_t r, g, b;
// Convert HSV color to RGB
WS2812_HSVtoRGB(120, 255, 255, &r, &g, &b);
// Set LED
WS2812_SetLED(&ws2812, 0, r, g, b);
```

## API Reference

### `void WS2812_Init(WS2812_HandleTypeDef* ws2812, SPI_HandleTypeDef* spi_handle)`

Initialize the WS2812 controller.

**Parameters:**
- `ws2812`: Pointer to WS2812 handle
- `spi_handle`: Pointer to SPI handle

### `void WS2812_SetLED(WS2812_HandleTypeDef* ws2812, uint8_t num, uint8_t r, uint8_t g, uint8_t b)`

Set the color of the specified LED.

**Parameters:**
- `ws2812`: Pointer to WS2812 handle
- `num`: LED index (0-LED_NUM-1)
- `r`: Red component (0-255)
- `g`: Green component (0-255)
- `b`: Blue component (0-255)

### `void WS2812_Update(WS2812_HandleTypeDef* ws2812)`

Update LED display.

**Parameters:**
- `ws2812`: Pointer to WS2812 handle

### `void WS2812_HSVtoRGB(uint16_t h, uint8_t s, uint8_t v, uint8_t* r, uint8_t* g, uint8_t* b)`

HSV to RGB color conversion.

**Parameters:**
- `h`: Hue (0-359)
- `s`: Saturation (0-255)
- `v`: Brightness (0-255)
- `r`: Pointer to red component
- `g`: Pointer to green component
- `b`: Pointer to blue component

## Notes

1. Make sure the SPI interface is properly initialized before use
2. WS2812 requires strict timing, so DMA transfer is used to ensure accuracy
3. Supports 3 LEDs by default. To change the number, modify the `WS2812_LED_NUM` macro definition in `ws2812.h`
4. LED data order is GRB (Green-Red-Blue)

## Dependencies

- STM32-style HAL library
- SPI interface
- DMA support

## Debugging Instructions

If you find that the LED does not light up, follow these steps to debug:

1. **Check SPI waveform**
   Use an oscilloscope to measure the MOSI pin of the SPI to observe if there is a waveform output:
   - If there is no waveform output, it is recommended to first change the SPI transmission function in the library to non-DMA mode, that is, change `HAL_SPI_Transmit_DMA` in the [WS2812_Update](./ws2812.c#L55-L57) function to `HAL_SPI_Transmit`, and then observe again with an oscilloscope to see if there is a waveform output.

2. **Analyze the cause**
   - If there is waveform output after changing to non-DMA mode, it means that the SPI interface is working properly, but there may be a problem with the DMA configuration. It is necessary to further check whether the SPI-DMA related code is configured correctly.
   - If there is still no waveform output after changing to non-DMA mode, it indicates that there may be a problem with the SPI interface configuration itself, and it is necessary to further check whether the SPI initialization code is correct.

3. **Timing adjustment**
   - If there is a waveform but the LED still does not light up, you are close to success. At this point, you need to adjust the SPI frequency division multiplier and the [BIT0_PULSE](./ws2812.c#L3-L3) and [BIT1_PULSE](./ws2812.c#L4-L4) values in the library according to the timing requirements of the WS2812 datasheet of the specific model you purchased, until the waveform timing falls within the range specified in the WS2812 datasheet of the specific model you purchased.