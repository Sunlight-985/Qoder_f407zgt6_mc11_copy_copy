# STM32 ES08A Servo Control Skill

## Skill Description
This skill provides comprehensive guidance for controlling ES08A servos on STM32F407 microcontrollers using PWM. It covers hardware configuration, driver implementation, and integration with EC11 rotary encoders for precise servo positioning.

## 适用场景
- STM32F407系列微控制器
- ES08A舵机（或其他标准PWM舵机，如SG90、MG996R等）
- 使用定时器PWM输出控制舵机
- 需要与EC11编码器等输入设备集成
- 需要实现手动/自动双模式控制

## 硬件要求

### 舵机参数
- 控制信号周期：20ms (50Hz)
- 控制信号脉宽：0.5ms ~ 2.5ms
- 角度范围：0° ~ 180°
- 工作电压：5V
- 工作电流：待机约10mA，运动时约100-200mA

### 硬件连接
```
STM32F407    ES08A Servo
--------     ------------
PA6 (TIM3_CH1) → 信号线 (橙色/黄色)
5V            → VCC (红色)
GND           → GND (棕色/黑色)
```

## STM32CubeMX配置

### 定时器配置（以TIM3为例）
1. **Clock Configuration**
   - 选择TIM3定时器
   - Clock Source: Internal Clock
   - Prescaler (PSC): 83 (适用于84MHz定时器时钟)
   - Counter Period (ARR): 20000
   - 计算公式：PWM频率 = 定时器时钟 / ((PSC+1) × (ARR+1))
   - 目标：50Hz (20ms周期)

2. **PWM Mode Configuration**
   - Channel: 选择Channel 1 (或其他可用通道)
   - Mode: PWM Generation CH1
   - PWM Mode: PWM mode 1
   - Pulse: 初始值1500 (90°位置)
   - Output Compare Preload: Enable

3. **GPIO Configuration**
   - 选择对应的GPIO引脚（如PA6）
   - Mode: Alternate Function Push Pull
   - Pull-up/Pull-down: No pull-up and no pull-down
   - Maximum output speed: Low或Medium
   - Alternate Function: TIM3 (根据具体引脚选择)

### 参数说明

#### PWM频率计算
```c
// STM32F407定时器时钟配置示例：
// 系统时钟: 168MHz
// APB1时钟: 42MHz
// TIM3时钟: 84MHz (APB1 × 2)

// 目标频率: 50Hz (20ms)
// 计算: 84MHz / (PSC+1) / (ARR+1) = 50Hz
// 设定: PSC = 83, ARR = 19999
// 实际: 84MHz / 84 / 20000 = 50Hz ✓
```

#### CCR值与角度关系
```c
// 标准舵机控制脉宽范围：0.5ms ~ 2.5ms
// 对应ARR值：
// ARR = 20000 (20ms)
// CCR_min = 0.5ms / 20ms × 20000 = 500  (0°)
// CCR_neutral = 1.5ms / 20ms × 20000 = 1500 (90°)
// CCR_max = 2.5ms / 20ms × 20000 = 2500 (180°)

// 通用计算公式：
// CCR = 500 + (angle / 180) × (2500 - 500)
// CCR = 500 + angle × 11.11
```

## 代码实现

### 1. 宏定义配置
```c
/* 舵机角度范围 */
#define SERVO_MIN_ANGLE 0
#define SERVO_MAX_ANGLE 180
#define SERVO_NEUTRAL_ANGLE 90

/* 舵机CCR值范围 */
#define SERVO_MIN_CCR 500
#define SERVO_MAX_CCR 2500
#define SERVO_NEUTRAL_CCR 1500

/* 舵机步进角度 */
#define SERVO_STEP 5

/* 舵机运动参数 */
#define SERVO_MOVE_DELAY_MS 20  // 舵机移动间隔
#define SERVO_SPEED_DEG_PER_SEC 100  // 舵机速度：度/秒
```

### 2. 舵机初始化
```c
/**
 * @brief 舵机初始化函数
 * @param htim 定时器句柄指针
 * @param channel PWM通道
 * @retval None
 */
void Servo_Init(TIM_HandleTypeDef *htim, uint32_t channel)
{
    // 启动PWM输出
    HAL_TIM_PWM_Start(htim, channel);

    // 设置到中位（90°）
    Servo_SetAngle(htim, channel, SERVO_NEUTRAL_ANGLE);

    // 等待舵机到达位置
    HAL_Delay(500);
}
```

### 3. 设置舵机角度
```c
/**
 * @brief 设置舵机角度
 * @param htim 定时器句柄指针
 * @param channel PWM通道
 * @param angle 目标角度 (0-180)
 * @retval None
 */
void Servo_SetAngle(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle)
{
    // 角度限幅
    if (angle > SERVO_MAX_ANGLE) {
        angle = SERVO_MAX_ANGLE;
    }

    // 计算CCR值
    uint16_t ccr = SERVO_MIN_CCR +
                   (uint32_t)(angle) * (SERVO_MAX_CCR - SERVO_MIN_CCR) / SERVO_MAX_ANGLE;

    // 设置PWM占空比
    __HAL_TIM_SET_COMPARE(htim, channel, ccr);
}
```

### 4. 舵机平滑移动
```c
/**
 * @brief 舵机平滑移动到目标角度
 * @param htim 定时器句柄指针
 * @param channel PWM通道
 * @param currentAngle 当前角度指针
 * @param targetAngle 目标角度
 * @retval None
 */
void Servo_SmoothMove(TIM_HandleTypeDef *htim, uint32_t channel,
                     uint8_t *currentAngle, uint8_t targetAngle)
{
    if (*currentAngle != targetAngle) {
        if (*currentAngle < targetAngle) {
            *currentAngle += SERVO_STEP;
            if (*currentAngle > targetAngle) {
                *currentAngle = targetAngle;
            }
        } else {
            *currentAngle -= SERVO_STEP;
            if (*currentAngle < targetAngle) {
                *currentAngle = targetAngle;
            }
        }
        Servo_SetAngle(htim, channel, *currentAngle);
    }
}
```

### 5. 自动扫描模式
```c
/**
 * @brief 舵机自动扫描函数
 * @param htim 定时器句柄指针
 * @param channel PWM通道
 * @param angle 当前角度指针
 * @param direction 扫描方向指针 (1: 增加, -1: 减少)
 * @retval None
 */
void Servo_AutoScan(TIM_HandleTypeDef *htim, uint32_t channel,
                   uint8_t *angle, int8_t *direction)
{
    if (*direction == 1) {
        *angle += SERVO_STEP;
        if (*angle >= SERVO_MAX_ANGLE) {
            *angle = SERVO_MAX_ANGLE;
            *direction = -1;
        }
    } else {
        *angle -= SERVO_STEP;
        if (*angle <= SERVO_MIN_ANGLE) {
            *angle = SERVO_MIN_ANGLE;
            *direction = 1;
        }
    }
    Servo_SetAngle(htim, channel, *angle);
}
```

## 与EC11编码器集成

### 编码器配置示例（TIM4）
```c
void EC11_Init(void)
{
    // 启动编码器模式
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);

    // 清零计数器
    __HAL_TIM_SET_COUNTER(&htim4, 0);
}
```

### 编码器读取与舵机控制
```c
void EC11_Read_and_ControlServo(TIM_HandleTypeDef *htim, uint32_t channel,
                               uint8_t *targetAngle)
{
    int16_t currentCount = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);
    static int16_t lastCount = 0;

    if (currentCount != lastCount) {
        int16_t diff = currentCount - lastCount;

        // 根据编码器方向调整舵机角度
        if (diff > 0) {
            *targetAngle += SERVO_STEP;
            if (*targetAngle > SERVO_MAX_ANGLE) {
                *targetAngle = SERVO_MAX_ANGLE;
            }
        } else if (diff < 0) {
            *targetAngle -= SERVO_STEP;
            if (*targetAngle < SERVO_MIN_ANGLE) {
                *targetAngle = SERVO_MIN_ANGLE;
            }
        }

        lastCount = currentCount;
    }
}
```

## 主循环示例

```c
// 全局变量
uint8_t servoAngle = 90;
uint8_t targetServoAngle = 90;
int8_t servoDirection = 1;
SystemMode systemMode = MANUAL_MODE;

// 主循环
while (1)
{
    // 读取编码器并更新目标角度（手动模式）
    if (systemMode == MANUAL_MODE) {
        EC11_Read_and_ControlServo(&htim3, TIM_CHANNEL_1, &targetServoAngle);
    }

    // 根据模式控制舵机
    if (systemMode == AUTO_SCAN_MODE) {
        Servo_AutoScan(&htim3, TIM_CHANNEL_1, &servoAngle, &servoDirection);
    } else {
        Servo_SmoothMove(&htim3, TIM_CHANNEL_1, &servoAngle, targetServoAngle);
    }

    // 控制移动速度
    HAL_Delay(50);  // 50ms周期 = 100°/秒
}
```

## 常见问题与解决

### 1. 舵机抖动
**可能原因**：
- PWM频率不正确（应该是50Hz）
- 电源不稳定或电流不足
- CCR值计算错误

**解决方法**：
- 检查定时器配置，确保ARR和PSC值正确
- 使用独立的5V电源供电，确保至少提供500mA电流
- 使用示波器检查PWM信号波形

### 2. 舵机无法到达0°或180°
**可能原因**：
- CCR值范围不适合该型号舵机
- 舵机机械限位限制

**解决方法**：
- 调整SERVO_MIN_CCR和SERVO_MAX_CCR值
- 不同舵机型号可能需要微调（尝试450-550和2450-2550范围）

### 3. 舵机响应慢
**可能原因**：
- 主循环延时过长
- 步进角度太小

**解决方法**：
- 减小HAL_Delay时间（如从100ms改为50ms）
- 增加SERVO_STEP值（如从5°改为10°）

### 4. 舵机运动不平滑
**可能原因**：
- 步进角度太大
- PWM信号不稳定

**解决方法**：
- 减小SERVO_STEP值（如从10°改为5°或2°）
- 检查定时器时钟配置，确保PWM稳定

## 性能优化建议

### 1. 使用定时器中断
```c
// 在定时器中断中更新舵机位置
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == &htim_move) {
        Servo_SmoothMove(&htim3, TIM_CHANNEL_1, &servoAngle, targetServoAngle);
    }
}
```

### 2. 多舵机控制
```c
// 定义舵机结构体
typedef struct {
    TIM_HandleTypeDef *htim;
    uint32_t channel;
    uint8_t currentAngle;
    uint8_t targetAngle;
} Servo_t;

Servo_t servos[4] = {
    {&htim3, TIM_CHANNEL_1, 90, 90},
    {&htim3, TIM_CHANNEL_2, 90, 90},
    {&htim3, TIM_CHANNEL_3, 90, 90},
    {&htim3, TIM_CHANNEL_4, 90, 90}
};
```

### 3. 功率管理
- 多个舵机同时运动时，确保电源充足
- 考虑添加电容滤波（1000uF电解电容 + 0.1uF陶瓷电容）
- 使用合适的驱动芯片（如PCA9685）控制多舵机

## 调试技巧

### 1. 使用示波器检查PWM信号
```
测量参数：
- 周期：20ms ± 0.1ms
- 0°时脉宽：0.5ms ± 0.05ms
- 90°时脉宽：1.5ms ± 0.05ms
- 180°时脉宽：2.5ms ± 0.05ms
```

### 2. 串口调试输出
```c
printf("Servo Angle: %d, CCR: %d\r\n", servoAngle, ccr);
```

### 3. LED状态指示
- 舵机移动时LED闪烁
- 到达目标位置后LED熄灭

## 安全注意事项

1. **电源安全**
   - 不要使用3.3V为舵机供电
   - 确保GND共地
   - 使用独立的5V电源

2. **机械安全**
   - 避免舵机超出机械限位
   - 不要强行限制舵机转动
   - 注意舵机负载，不要超过额定扭矩

3. **电气安全**
   - PWM信号线不要接错
   - 避免短路（尤其是VCC和GND）
   - 使用适当的限流电阻

## 扩展应用

### 1. 云台控制
```c
// 双舵机控制（水平和垂直）
void Gimbal_SetPosition(uint8_t yaw, uint8_t pitch)
{
    Servo_SetAngle(&htim3, TIM_CHANNEL_1, yaw);    // 水平
    Servo_SetAngle(&htim3, TIM_CHANNEL_2, pitch);   // 垂直
}
```

### 2. 机械臂控制
```c
// 多关节控制
typedef struct {
    uint8_t base;      // 底座
    uint8_t shoulder;  // 肩部
    uint8_t elbow;     // 肘部
    uint8_t gripper;   // 夹爪
} RobotArm_t;
```

### 3. 传感器反馈
```c
// 使用电位计反馈实际位置
float Servo_GetActualPosition(ADC_HandleTypeDef *hadc)
{
    uint16_t adcValue = HAL_ADC_GetValue(hadc);
    return (float)adcValue / 4095.0f * 180.0f;
}
```

## 相关资源

### 数据手册
- STM32F407数据手册
- ES08A舵机规格书
- STM32 HAL库手册

### 参考代码
- STM32CubeMX生成的工程模板
- HAL库示例代码

### 在线资源
- STM32官方文档
- PWM舵机控制原理
- 定时器配置教程

## 版本历史

- v1.0 (2026-03-24): 初始版本，基于STM32F407+ES08A实战项目
- 包含完整的配置、代码实现和调试指南

## 许可证

本Skill文档基于实际工程经验总结，可自由使用和修改。
