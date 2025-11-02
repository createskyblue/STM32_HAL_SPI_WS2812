# WS2812 LED库

这是一个用于控制WS2812 LED灯带的库，专为带有类STM32风格的HAL库微控制器设计。该库使用SPI接口和DMA传输来高效控制LED。

## 语言选择

[👉让我们说中文](README_CN.md) | [👉Let’s Speak English](README.md)


## 特性

- 面向对象设计，使用`WS2812_HandleTypeDef`结构体管理状态
- 通过SPI和DMA实现高效的数据传输
- 支持RGB颜色设置
- 内置HSV到RGB颜色转换功能
- 支持多LED控制

## 硬件连接

WS2812 LED需要通过一个SPI MOSI引脚连接到控制器。库使用SPI接口来生成WS2812所需的严格时序信号。

## 使用方法

### 1. 初始化

```c
#include "ws2812.h"

WS2812_HandleTypeDef ws2812;

// 初始化WS2812库，绑定到SPI句柄
WS2812_Init(&ws2812, &hspi2);
```

### 2. 设置LED颜色

```c
// 设置第一个LED为红色
WS2812_SetLED(&ws2812, 0, 255, 0, 0);

// 设置第二个LED为绿色
WS2812_SetLED(&ws2812, 1, 0, 255, 0);

// 设置第三个LED为蓝色
WS2812_SetLED(&ws2812, 2, 0, 0, 255);
```

### 3. 更新LED显示

```c
// 更新LED显示
WS2812_Update(&ws2812);
```

### 4. 使用HSV颜色

```c
uint8_t r, g, b;
// 将HSV颜色转换为RGB
WS2812_HSVtoRGB(120, 255, 255, &r, &g, &b);
// 设置LED
WS2812_SetLED(&ws2812, 0, r, g, b);
```

## API参考

### `void WS2812_Init(WS2812_HandleTypeDef* ws2812, SPI_HandleTypeDef* spi_handle)`

初始化WS2812控制器。

**参数:**
- `ws2812`: WS2812句柄指针
- `spi_handle`: SPI句柄指针

### `void WS2812_SetLED(WS2812_HandleTypeDef* ws2812, uint8_t num, uint8_t r, uint8_t g, uint8_t b)`

设置指定LED的颜色。

**参数:**
- `ws2812`: WS2812句柄指针
- `num`: LED编号 (0-LED_NUM-1)
- `r`: 红色分量 (0-255)
- `g`: 绿色分量 (0-255)
- `b`: 蓝色分量 (0-255)

### `void WS2812_Update(WS2812_HandleTypeDef* ws2812)`

更新LED显示。

**参数:**
- `ws2812`: WS2812句柄指针

### `void WS2812_HSVtoRGB(uint16_t h, uint8_t s, uint8_t v, uint8_t* r, uint8_t* g, uint8_t* b)`

HSV转RGB颜色转换。

**参数:**
- `h`: 色相 (0-359)
- `s`: 饱和度 (0-255)
- `v`: 明度 (0-255)
- `r`: 红色分量指针
- `g`: 绿色分量指针
- `b`: 蓝色分量指针

## 注意事项

1. 使用前请确保SPI接口已正确初始化
2. WS2812需要严格的时序，因此使用DMA传输以确保准确性
3. 默认支持3个LED，如需更改数量，请修改`ws2812.h`中的`WS2812_LED_NUM`宏定义
4. LED数据顺序为GRB（绿-红-蓝）

## 依赖

- 类STM32 HAL库
- SPI接口
- DMA支持

## 调试说明

如果发现LED不亮，请按以下步骤进行调试：

1. **检查SPI波形**
   使用示波器测量SPI的MOSI引脚，观察是否有波形输出：
   - 如果没有波形输出，建议先将库中的SPI传输函数改为非DMA模式，即把[WS2812_Update](./ws2812.c#L55-L57)函数中的`HAL_SPI_Transmit_DMA`改为`HAL_SPI_Transmit`，然后再次用示波器观察是否有波形输出。

2. **分析问题原因**
   - 如果改为非DMA模式后有波形输出，说明SPI接口工作正常，但DMA配置可能存在问题，需要进一步检查SPI-DMA的相关代码是否正确配置。
   - 如果改为非DMA模式后仍然没有波形输出，说明SPI接口本身配置可能存在问题，需要进一步检查SPI的初始化代码是否正确。

3. **时序调整**
   - 如果有波形但LED仍然不亮，说明你已经接近成功。这时需要根据你买的特定型号的WS2812数据手册的时序要求，调整SPI分频倍数以及库中的[BIT0_PULSE](./ws2812.c#L3-L3)和[BIT1_PULSE](./ws2812.c#L4-L4)值，直到波形时序落入你买的特定型号WS2812数据手册规定的范围内为止.