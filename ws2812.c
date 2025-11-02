#include "ws2812.h"

#define BIT0_PULSE 0x80
#define BIT1_PULSE 0xC0

/**
 * @brief 初始化WS2812控制器
 * @param ws2812 WS2812句柄指针
 * @param spi_handle SPI句柄指针
 */
void WS2812_Init(WS2812_HandleTypeDef* ws2812, SPI_HandleTypeDef* spi_handle) {
    ws2812->spi_handle = spi_handle;
    
    // 初始化LED缓冲区为全0（所有LED关闭）
    for (int i = 0; i < WS2812_LED_NUM * 24; i++) {
        ws2812->led_buffer[i] = 0;
    }
}

/**
 * @brief 设置指定LED的颜色
 * @param ws2812 WS2812句柄指针
 * @param num LED编号 (0-2)
 * @param r 红色分量 (0-255)
 * @param g 绿色分量 (0-255)
 * @param b 蓝色分量 (0-255)
 */
void WS2812_SetLED(WS2812_HandleTypeDef* ws2812, uint8_t num, uint8_t r, uint8_t g, uint8_t b) {
    uint8_t* p = ws2812->led_buffer + num * 24;
    
    // WS2812使用GRB顺序
    for (int i = 0; i < 8; i++) {
        *p++ = (g & 0x80) ? BIT1_PULSE : BIT0_PULSE;
        g <<= 1;
    }
    
    for (int i = 0; i < 8; i++) {
        *p++ = (r & 0x80) ? BIT1_PULSE : BIT0_PULSE;
        r <<= 1;
    }
    
    for (int i = 0; i < 8; i++) {
        *p++ = (b & 0x80) ? BIT1_PULSE : BIT0_PULSE;
        b <<= 1;
    }
}

/**
 * @brief 更新LED显示
 * @param ws2812 WS2812句柄指针
 */
void WS2812_Update(WS2812_HandleTypeDef* ws2812) {
    HAL_SPI_Transmit_DMA(ws2812->spi_handle, ws2812->led_buffer, WS2812_LED_NUM * 24);
}

/**
 * @brief HSV转RGB函数
 * @param h 色相 (0-359)
 * @param s 饱和度 (0-255)
 * @param v 明度 (0-255)
 * @param r 红色分量指针
 * @param g 绿色分量指针
 * @param b 蓝色分量指针
 */
void WS2812_HSVtoRGB(uint16_t h, uint8_t s, uint8_t v, uint8_t* r, uint8_t* g, uint8_t* b) {
    uint8_t region, remainder, p, q, t;

    if (s == 0) {
        *r = *g = *b = v;
        return;
    }

    h %= 360;
    region = h / 60;
    remainder = (h % 60) * 255 / 60;

    p = (v * (255 - s)) >> 8;
    q = (v * (255 - ((s * remainder) >> 8))) >> 8;
    t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;

    switch (region) {
        case 0:
            *r = v; *g = t; *b = p;
            break;
        case 1:
            *r = q; *g = v; *b = p;
            break;
        case 2:
            *r = p; *g = v; *b = t;
            break;
        case 3:
            *r = p; *g = q; *b = v;
            break;
        case 4:
            *r = t; *g = p; *b = v;
            break;
        default:
            *r = v; *g = p; *b = q;
            break;
    }
}