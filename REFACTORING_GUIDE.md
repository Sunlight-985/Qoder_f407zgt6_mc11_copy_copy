# STM32舵机控制系统重构文档

## 📋 项目概述

本项目已从单文件结构重构为基于 **PWM Servo Control Universal v2** 技能的三层架构设计。

---

## 🏗️ 架构设计

### 三层架构

```
┌─────────────────────────────────────────┐
│   Application Control Layer (ACL)       │
│   - 控制器逻辑                          │
│   - 按键处理                            │
│   - LED状态指示                         │
│   - 系统模式管理                        │
├─────────────────────────────────────────┤
│   Device Driver Layer (DDL)             │
│   - 舵机驱动（Servo_t）                 │
│   - 编码器驱动（Encoder_t）             │
│   - 通用API接口                         │
│   - 设备参数抽象                        │
├─────────────────────────────────────────┤
│   Hardware Abstraction Layer (HAL)      │
│   - STM32 PWM定时器封装                 │
│   - STM32 编码器封装                    │
│   - GPIO LED封装                        │
└─────────────────────────────────────────┘
```

---

## 📁 文件结构

### 头文件 (Core/Inc/)

| 文件 | 层级 | 描述 |
|------|------|------|
| `servo_hal.h` | HAL | PWM舵机硬件抽象接口 |
| `encoder_hal.h` | HAL | 编码器硬件抽象接口 |
| `led_hal.h` | HAL | LED硬件抽象接口 |
| `servo_ddl.h` | DDL | 舵机设备驱动接口 |
| `encoder_ddl.h` | DDL | 编码器设备驱动接口 |
| `controller_acl.h` | ACL | 应用控制器接口 |
| `servo_params.h` | DDL | 舵机参数库 |
| `system_config.h` | 配置 | 系统配置参数 |

### 源文件 (Core/Src/)

| 文件 | 描述 |
|------|------|
| `servo_hal.c` | STM32 PWM定时器实现 |
| `encoder_hal.c` | STM32 编码器实现 |
| `led_hal.c` | STM32 LED GPIO实现 |
| `servo_ddl.c` | 舵机驱动逻辑实现 |
| `encoder_ddl.c` | 编码器驱动逻辑实现 |
| `controller_acl.c` | 控制器逻辑实现 |
| `servo_params.c` | 舵机参数库实现 |
| `system_config.c` | 系统配置函数实现 |
| `main.c` | 主程序（大幅简化） |

---

## 🔄 主要改动

### 1. HAL层（硬件抽象层）

#### **servo_hal.h/c**
- 统一PWM初始化接口
- 支持平台无关的CCR设置
- 错误处理机制

#### **encoder_hal.h/c**
- 统一编码器初始化接口
- 支持平台无关的计数器读写
- 按键状态读取抽象

#### **led_hal.h/c**
- 统一LED控制接口
- 支持高/低电平有效配置
- 状态查询功能

### 2. DDL层（设备驱动层）

#### **servo_ddl.h/c**
- 舵机对象管理（Servo_t）
- 参数化配置（Servo_Params_t）
- 平滑移动算法
- 自动扫描功能
- 诊断接口

#### **encoder_ddl.h/c**
- 编码器对象管理（Encoder_t）
- 增量值计算
- 按键状态变化检测
- 诊断接口

#### **servo_params.h/c**
- 预定义舵机型号参数
  - ES08A（本项目使用）
  - SG90
  - MG996R
  - HS-422
  - S3003
- 参数验证功能
- 型号查找功能

### 3. ACL层（应用控制层）

#### **controller_acl.h/c**
- 控制器对象管理（Controller_t）
- 系统模式管理（手动/自动扫描）
- 编码器输入处理
- 按键事件处理
- LED状态管理
- 系统状态输出

### 4. 配置层

#### **system_config.h/c**
- 集中管理所有配置参数
- 舵机角度范围
- 定时参数
- LED参数
- 调试开关

### 5. 主程序简化

**改写前：** main.c 包含所有逻辑（400+ 行）  
**改写后：** main.c 仅包含初始化和主循环（~70 行）

```c
int main(void) {
    // HAL初始化
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM3_Init();
    MX_TIM4_Init();
    MX_USART3_UART_Init();

    // 控制器初始化
    Controller_Init(&controller);

    // 主循环
    while (1) {
        Controller_Update(&controller);
        System_Delay(LOOP_DELAY_MS);
    }
}
```

---

## ✅ 保持的功能

- ✅ EC11编码器控制（顺时针+5°，逆时针-5°）
- ✅ 短按归中（<2秒，快速闪烁）
- ✅ 长按切换模式（≥2秒）
- ✅ 自动扫描模式（0°↔180°）
- ✅ LED状态指示（正常闪烁/快闪/熄灭）
- ✅ 串口调试输出
- ✅ 平滑移动算法

---

## 🎯 新增功能

### 1. 错误处理
- 所有API函数返回状态码
- 参数验证机制
- 硬件错误检测

### 2. 诊断功能
- 舵机诊断（移动次数、响应时间）
- 编码器诊断（旋转次数、按键次数）
- 控制器诊断（循环次数、模式切换）

### 3. 调试输出
- 可配置的调试开关
- 结构化的状态输出
- 详细的错误信息

### 4. 参数库
- 预定义5种舵机型号
- 参数验证功能
- 型号查找接口

### 5. 可扩展性
- 支持多舵机控制
- 支持多种输入设备
- 支持自定义控制模式

---

## 🚀 使用示例

### 初始化

```c
#include "controller_acl.h"
#include "servo_params.h"

/* 创建对象 */
Servo_t servo;
Encoder_t encoder;
LED_Config_t led_config;
Controller_t controller;

/* 初始化 */
servo.timer_handle = &htim3;
servo.channel = TIM_CHANNEL_1;
encoder.timer_handle = &htim4;
encoder.button_port = EC11_SW_GPIO_Port;
encoder.button_pin = EC11_SW_Pin;
led_config.port = GPIOB;
led_config.pin = GPIO_PIN_2;
led_config.active_level = 1;

controller.servo = &servo;
controller.encoder = &encoder;
controller.led_handle = &led_config;

Controller_Init(&controller);
```

### 主循环

```c
while (1) {
    Controller_Update(&controller);
    System_Delay(LOOP_DELAY_MS);
}
```

### 直接控制舵机

```c
/* 设置角度 */
Servo_SetAngle(&servo, 90);

/* 平滑移动 */
Servo_SmoothMove(&servo, 180);

/* 自动扫描 */
int8_t direction = 1;
Servo_AutoScan(&servo, &direction);
```

### 读取编码器

```c
/* 读取当前值 */
int16_t value = Encoder_Read(&encoder);

/* 获取增量 */
int16_t delta = Encoder_GetDelta(&encoder);

/* 读取按键 */
uint8_t pressed = Encoder_IsButtonPressed(&encoder);
```

---

## 📊 性能对比

| 指标 | 原代码 | 重构后 | 改进 |
|------|--------|--------|------|
| main.c 行数 | 430 | 70 | ↓84% |
| 可维护性 | 中 | 高 | ↑ |
| 可移植性 | 低 | 高 | ↑ |
| 可扩展性 | 低 | 高 | ↑ |
| 文件数量 | 1 | 16 | 模块化 |
| 代码复用 | 无 | 高 | ↑ |

---

## 🔧 移植到其他平台

### ESP32移植示例

```c
/* HAL层实现 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg) {
    ledcSetup(pwm_cfg->channel, 50, 16);
    ledcAttachPin(pwm_cfg->pin, pwm_cfg->channel);
    return 0;
}

void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr) {
    ledcWrite(channel, ccr);
}
```

### Arduino移植示例

```c
/* HAL层实现 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg) {
    analogWriteResolution(16);
    analogWriteFrequency(pwm_cfg->pin, 50);
    return 0;
}

void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr) {
    uint8_t pin = *((uint8_t *)htim);
    uint16_t pwm_value = map(ccr, 0, 65535, 0, 255);
    analogWrite(pin, pwm_value);
}
```

**注意：** 仅需修改HAL层，DDL和ACL层无需更改！

---

## 📝 编译说明

### Keil MDK

1. 将所有新文件添加到项目
2. 确保头文件路径正确
3. 编译项目

### Makefile

确保 Makefile 包含所有新文件：
```makefile
C_SOURCES = \
  Core/Src/main.c \
  Core/Src/servo_hal.c \
  Core/Src/encoder_hal.c \
  Core/Src/led_hal.c \
  Core/Src/servo_ddl.c \
  Core/Src/encoder_ddl.c \
  Core/Src/controller_acl.c \
  Core/Src/servo_params.c \
  Core/Src/system_config.c \
  ...
```

---

## 🐛 故障排查

### 编译错误

**问题：** 找不到头文件  
**解决：** 检查 include 路径是否包含 `Core/Inc`

**问题：** 未定义的引用  
**解决：** 确保所有源文件已添加到编译列表

### 运行时错误

**问题：** 舵机不动作  
**解决：**
1. 检查 TIM3 是否已初始化
2. 检查 PWM 频率是否为 50Hz
3. 使用 `Servo_DebugInfo()` 查看状态

**问题：** 编码器无响应  
**解决：**
1. 检查 TIM4 是否已初始化
2. 检查引脚配置是否正确
3. 使用 `Encoder_DebugInfo()` 查看状态

---

## 📖 参考资料

- **PWM Servo Control Universal v2 Skill**: `.qoder/skills/pwm-servo-control-universal-v2.md`
- **STM32F407 数据手册**: ST官网
- **STM32 HAL 库文档**: ST官网
- **ES08A 舵机规格**: 厂商数据手册

---

## 📅 版本历史

### v2.0 (2026-03-24)
- ✨ 重构为三层架构
- ✨ 添加错误处理机制
- ✨ 添加诊断功能
- ✨ 添加参数库
- 📦 模块化设计
- 📝 完善文档

### v1.0 (2026-03-24)
- 🎉 初始版本
- 📦 单文件实现
- ✅ 基本功能完成

---

## 👥 贡献者

- **架构设计**: Qoder Skill System
- **代码实现**: 基于原始项目重构
- **文档编写**: 自动化助手

---

## 📄 许可证

本项目基于原始 STM32 项目重构，遵循相同的使用许可。
