#ifndef __WS2812_H__
#define __WS2812_H__

#include "main.h"
#include "spi.h"

// 定义LED数量
#define WS2812_LED_NUM 3

// WS2812类结构体定义
typedef struct {
    SPI_HandleTypeDef* spi_handle;  // SPI句柄
    uint8_t led_buffer[WS2812_LED_NUM * 24];  // LED数据缓冲区
} WS2812_HandleTypeDef;

// 函数声明
void WS2812_Init(WS2812_HandleTypeDef* ws2812, SPI_HandleTypeDef* spi_handle);
void WS2812_SetLED(WS2812_HandleTypeDef* ws2812, uint8_t num, uint8_t r, uint8_t g, uint8_t b);
void WS2812_Update(WS2812_HandleTypeDef* ws2812);
void WS2812_HSVtoRGB(uint16_t h, uint8_t s, uint8_t v, uint8_t* r, uint8_t* g, uint8_t* b);

#endif /* __WS2812_H__ */