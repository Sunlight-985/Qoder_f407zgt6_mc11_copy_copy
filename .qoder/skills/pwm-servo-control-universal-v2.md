# PWM Servo Control Universal Skill

## Skill Description
This skill provides a **platform-independent, modular framework** for controlling PWM servos across different microcontroller architectures. It implements a **layered architecture** that separates hardware abstraction, device abstraction, and control logic, making it adaptable to any MCU platform (STM32, ESP32, Arduino, PIC, etc.) and servo model (ES08A, SG90, MG996R, etc.).

## 适用场景
- **多平台嵌入式开发**：STM32、ESP32、Arduino、PIC、AVR等
- **多种舵机型号**：ES08A、SG90、MG996R、HS-422、S3003等标准PWM舵机
- **分层架构设计**：硬件抽象层(HAL) + 设备驱动层(DDL) + 应用控制层(ACL)
- **多种输入集成**：编码器、按键、串口、I2C、SPI等输入设备
- **复杂控制需求**：手动/自动双模式、多舵机协调、传感器反馈

## 架构设计

### 三层架构模型
```
┌─────────────────────────────────────────┐
│   Application Control Layer (ACL)       │
│   - 多模式控制逻辑                      │
│   - 传感器融合算法                     │
│   - 用户交互接口                        │
├─────────────────────────────────────────┤
│   Device Driver Layer (DDL)             │
│   - 舵机对象管理                        │
│   - 通用API接口                         │
│   - 设备参数抽象                        │
├─────────────────────────────────────────┤
│   Hardware Abstraction Layer (HAL)      │
│   - PWM定时器抽象                       │
│   - 平台适配接口                        │
│   - 底层驱动封装                        │
└─────────────────────────────────────────┘
```

### 模块化设计原则
1. **硬件无关性**：控制逻辑与具体MCU解耦
2. **参数可配置**：所有硬件参数通过配置文件管理
3. **接口标准化**：统一的API接口，便于移植
4. **可扩展性**：支持新增舵机型号和输入设备

---

## Hardware Abstraction Layer (HAL)

### HAL 接口定义
```c
/* 硬件抽象层接口 - 需要根据目标平台实现 */

/**
 * @brief PWM定时器初始化
 * @param pwm_cfg PWM配置结构体指针
 * @return 0成功, -1失败
 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg);

/**
 * @brief 设置PWM占空比
 * @param htim PWM句柄
 * @param channel PWM通道
 * @param ccr 比较值
 */
void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr);

/**
 * @brief 启动PWM输出
 * @param htim PWM句柄
 * @param channel PWM通道
 * @return 0成功, -1失败
 */
int HAL_PWM_Start(void *htim, uint32_t channel);

/**
 * @brief 获取系统当前时间戳(ms)
 * @return 时间戳
 */
uint32_t HAL_GetTick(void);

/**
 * @brief 延时函数
 * @param ms 延时时间(ms)
 */
void HAL_Delay(uint32_t ms);
```

### 平台适配示例

#### STM32 平台适配
```c
/* STM32 HAL实现 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg) {
    TIM_HandleTypeDef *htim = (TIM_HandleTypeDef *)pwm_cfg->timer_handle;
    
    // 配置定时器时钟
    htim->Init.Prescaler = pwm_cfg->prescaler;
    htim->Init.CounterMode = TIM_COUNTERMODE_UP;
    htim->Init.Period = pwm_cfg->period;
    htim->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    
    if (HAL_TIM_PWM_Init(htim) != HAL_OK) {
        return -1;
    }
    
    // 配置PWM通道
    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = pwm_cfg->initial_ccr;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    
    if (HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, pwm_cfg->channel) != HAL_OK) {
        return -1;
    }
    
    return 0;
}

void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr) {
    __HAL_TIM_SET_COMPARE((TIM_HandleTypeDef *)htim, channel, ccr);
}
```

#### Arduino 平台适配
```c
/* Arduino实现 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg) {
    analogWriteResolution(16); // 16位分辨率
    analogWriteFrequency(pwm_cfg->pin, 50); // 50Hz频率
    return 0;
}

void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr) {
    uint8_t pin = *((uint8_t *)htim);
    uint16_t pwm_value = map(ccr, 0, 65535, 0, 255);
    analogWrite(pin, pwm_value);
}
```

#### ESP32 平台适配
```c
/* ESP32实现 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg) {
    ledcSetup(pwm_cfg->channel, 50, 16); // 50Hz, 16位
    ledcAttachPin(pwm_cfg->pin, pwm_cfg->channel);
    return 0;
}

void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr) {
    ledcWrite(channel, ccr);
}
```

---

## Device Driver Layer (DDL)

### 舵机数据结构
```c
/* 舵机配置参数 */
typedef struct {
    const char *model;              // 舵机型号
    uint16_t min_pulse_us;          // 最小脉宽(0.5ms = 500)
    uint16_t max_pulse_us;          // 最大脉宽(2.5ms = 2500)
    uint16_t neutral_pulse_us;      // 中位脉宽(1.5ms = 1500)
    uint16_t min_angle;             // 最小角度(0°)
    uint16_t max_angle;             // 最大角度(180°)
    uint16_t speed_deg_per_sec;     // 运动速度(度/秒)
    uint16_t move_delay_ms;         // 移动间隔(ms)
} Servo_Params_t;

/* 舵机控制结构体 */
typedef struct {
    Servo_Params_t *params;        // 舵机参数
    void *timer_handle;            // 定时器句柄
    uint32_t channel;              // PWM通道
    uint8_t pin;                   // GPIO引脚号(Arduino/ESP32)
    uint16_t current_angle;         // 当前角度
    uint16_t target_angle;          // 目标角度
    uint16_t step_angle;            // 步进角度
    uint8_t is_moving;             // 运动状态标志
    uint32_t last_update_time;     // 上次更新时间
} Servo_t;
```

### 通用舵机参数表
```c
/* 预定义舵机型号参数 */
Servo_Params_t SERVO_ES08A = {
    .model = "ES08A",
    .min_pulse_us = 500,
    .max_pulse_us = 2500,
    .neutral_pulse_us = 1500,
    .min_angle = 0,
    .max_angle = 180,
    .speed_deg_per_sec = 100,
    .move_delay_ms = 20
};

Servo_Params_t SERVO_SG90 = {
    .model = "SG90",
    .min_pulse_us = 500,
    .max_pulse_us = 2400,
    .neutral_pulse_us = 1500,
    .min_angle = 0,
    .max_angle = 180,
    .speed_deg_per_sec = 60,
    .move_delay_ms = 20
};

Servo_Params_t SERVO_MG996R = {
    .model = "MG996R",
    .min_pulse_us = 500,
    .max_pulse_us = 2500,
    .neutral_pulse_us = 1500,
    .min_angle = 0,
    .max_angle = 180,
    .speed_deg_per_sec = 120,
    .move_delay_ms = 20
};
```

### 舵机API接口
```c
/**
 * @brief 舵机初始化
 * @param servo 舵机结构体指针
 * @return 0成功, -1失败
 */
int Servo_Init(Servo_t *servo);

/**
 * @brief 设置舵机角度(0-180°)
 * @param servo 舵机结构体指针
 * @param angle 目标角度
 * @return 0成功, -1参数错误
 */
int Servo_SetAngle(Servo_t *servo, uint16_t angle);

/**
 * @brief 平滑移动到目标角度
 * @param servo 舵机结构体指针
 * @param target_angle 目标角度
 * @return 0移动完成, 1移动中, -1参数错误
 */
int Servo_SmoothMove(Servo_t *servo, uint16_t target_angle);

/**
 * @brief 自动扫描模式
 * @param servo 舵机结构体指针
 * @param direction 扫描方向指针(1:增加, -1:减少)
 */
void Servo_AutoScan(Servo_t *servo, int8_t *direction);

/**
 * @brief 舵机位置更新(在定时中断或主循环中调用)
 * @param servo 舵机结构体指针
 */
void Servo_Update(Servo_t *servo);
```

### 舵机功能实现
```c
/**
 * @brief 计算角度对应的CCR值
 * @param servo 舵机结构体指针
 * @param angle 角度
 * @return CCR值
 */
static uint16_t Servo_CalculateCCR(Servo_t *servo, uint16_t angle) {
    uint32_t ccr_range = servo->params->max_pulse_us - servo->params->min_pulse_us;
    uint32_t angle_range = servo->params->max_angle - servo->params->min_angle;
    
    return servo->params->min_pulse_us + 
           (angle * ccr_range / angle_range);
}

/**
 * @brief 舵机初始化
 */
int Servo_Init(Servo_t *servo) {
    if (!servo || !servo->params) {
        return -1;
    }
    
    // 初始化PWM
    PWM_Config_t pwm_cfg = {
        .timer_handle = servo->timer_handle,
        .channel = servo->channel,
        .pin = servo->pin,
        .frequency = 50, // 50Hz标准频率
        .resolution = 16 // 16位分辨率(0-65535)
    };
    
    if (HAL_PWM_Init(&pwm_cfg) != 0) {
        return -1;
    }
    
    // 启动PWM
    HAL_PWM_Start(servo->timer_handle, servo->channel);
    
    // 设置到中位
    servo->current_angle = 90;
    servo->target_angle = 90;
    Servo_SetAngle(servo, 90);
    
    // 等待舵机到达中位
    HAL_Delay(500);
    
    servo->is_moving = 0;
    return 0;
}

/**
 * @brief 设置舵机角度
 */
int Servo_SetAngle(Servo_t *servo, uint16_t angle) {
    if (!servo || !servo->params) {
        return -1;
    }
    
    // 角度限幅
    if (angle < servo->params->min_angle) {
        angle = servo->params->min_angle;
    } else if (angle > servo->params->max_angle) {
        angle = servo->params->max_angle;
    }
    
    // 计算CCR值并设置
    uint16_t ccr = Servo_CalculateCCR(servo, angle);
    HAL_PWM_SetCCR(servo->timer_handle, servo->channel, ccr);
    
    servo->current_angle = angle;
    return 0;
}

/**
 * @brief 平滑移动到目标角度
 */
int Servo_SmoothMove(Servo_t *servo, uint16_t target_angle) {
    if (!servo || !servo->params) {
        return -1;
    }
    
    servo->target_angle = target_angle;
    
    if (servo->current_angle != target_angle) {
        if (servo->current_angle < target_angle) {
            servo->current_angle += servo->step_angle;
            if (servo->current_angle > target_angle) {
                servo->current_angle = target_angle;
            }
        } else {
            servo->current_angle -= servo->step_angle;
            if (servo->current_angle < target_angle) {
                servo->current_angle = target_angle;
            }
        }
        
        Servo_SetAngle(servo, servo->current_angle);
        servo->is_moving = 1;
        return 1; // 移动中
    }
    
    servo->is_moving = 0;
    return 0; // 移动完成
}

/**
 * @brief 自动扫描模式
 */
void Servo_AutoScan(Servo_t *servo, int8_t *direction) {
    if (!servo || !servo->params) {
        return;
    }
    
    if (*direction == 1) {
        servo->target_angle += servo->step_angle;
        if (servo->target_angle >= servo->params->max_angle) {
            servo->target_angle = servo->params->max_angle;
            *direction = -1;
        }
    } else {
        servo->target_angle -= servo->step_angle;
        if (servo->target_angle <= servo->params->min_angle) {
            servo->target_angle = servo->params->min_angle;
            *direction = -1;
        }
    }
    
    Servo_SetAngle(servo, servo->target_angle);
}

/**
 * @brief 舵机位置更新(在主循环中调用)
 */
void Servo_Update(Servo_t *servo) {
    uint32_t current_time = HAL_GetTick();
    
    if (current_time - servo->last_update_time >= servo->params->move_delay_ms) {
        if (servo->current_angle != servo->target_angle) {
            Servo_SmoothMove(servo, servo->target_angle);
        }
        servo->last_update_time = current_time;
    }
}
```

---

## Application Control Layer (ACL)

### 多模式控制框架
```c
/* 系统模式定义 */
typedef enum {
    MODE_MANUAL = 0,       // 手动模式
    MODE_AUTO_SCAN,        // 自动扫描
    MODE_SENSORS_FEEDBACK, // 传感器反馈
    MODE_COORDINATED,      // 多舵机协调
    MODE_CUSTOM            // 自定义模式
} SystemMode_t;

/* 输入设备抽象 */
typedef struct {
    const char *device_type;    // 设备类型(编码器/按键/串口等)
    void *device_handle;        // 设备句柄
    void (*read_func)(void *handle, int16_t *value); // 读取函数
} InputDevice_t;

/* 控制器结构体 */
typedef struct {
    Servo_t *servos;            // 舵机数组
    uint8_t servo_count;         // 舵机数量
    InputDevice_t *input_device; // 输入设备
    SystemMode_t current_mode;   // 当前模式
    void (*update_func)(void);   // 更新函数
} Controller_t;
```

### 输入设备集成

#### EC11编码器抽象
```c
/**
 * @brief 编码器读取接口
 * @param handle 设备句柄
 * @param value 读取值指针
 */
void Encoder_Read(void *handle, int16_t *value) {
    // 平台相关实现
    // STM32: __HAL_TIM_GET_COUNTER((TIM_HandleTypeDef *)handle)
    // Arduino: 读取Encoder库
    // ESP32: 使用ESP32Encoder库
}
```

#### 串口输入抽象
```c
/**
 * @brief 串口命令解析
 * @param handle 设备句柄
 * @param value 解析结果指针
 */
void Serial_ReadCommand(void *handle, int16_t *value) {
    // 解析串口命令，如:"SERVO1 90"
    // 转换为目标角度
}
```

### 多模式控制实现
```c
/**
 * @brief 手动模式控制
 */
void Mode_Manual(Controller_t *controller) {
    int16_t input_value = 0;
    
    // 读取输入设备
    controller->input_device->read_func(
        controller->input_device->device_handle, 
        &input_value
    );
    
    // 更新目标角度
    for (uint8_t i = 0; i < controller->servo_count; i++) {
        controller->servos[i].target_angle += input_value;
        
        // 角度限幅
        if (controller->servos[i].target_angle > 
            controller->servos[i].params->max_angle) {
            controller->servos[i].target_angle = 
                controller->servos[i].params->max_angle;
        } else if (controller->servos[i].target_angle < 
                   controller->servos[i].params->min_angle) {
            controller->servos[i].target_angle = 
                controller->servos[i].params->min_angle;
        }
    }
}

/**
 * @brief 自动扫描模式
 */
void Mode_AutoScan(Controller_t *controller) {
    static int8_t directions[MAX_SERVO_COUNT] = {1};
    
    for (uint8_t i = 0; i < controller->servo_count; i++) {
        Servo_AutoScan(&controller->servos[i], &directions[i]);
    }
}

/**
 * @brief 传感器反馈模式
 */
void Mode_SensorFeedback(Controller_t *controller) {
    // 读取传感器数据(如电位计、陀螺仪等)
    // 计算目标角度
    // 更新舵机位置
    
    float sensor_value = Read_Sensor(); // 平台相关实现
    uint16_t target_angle = (uint16_t)(sensor_value * 180.0f);
    
    for (uint8_t i = 0; i < controller->servo_count; i++) {
        controller->servos[i].target_angle = target_angle;
    }
}

/**
 * @brief 主控制循环
 */
void Controller_Update(Controller_t *controller) {
    switch (controller->current_mode) {
        case MODE_MANUAL:
            Mode_Manual(controller);
            break;
        case MODE_AUTO_SCAN:
            Mode_AutoScan(controller);
            break;
        case MODE_SENSORS_FEEDBACK:
            Mode_SensorFeedback(controller);
            break;
        case MODE_COORDINATED:
            // 多舵机协调控制
            break;
        case MODE_CUSTOM:
            // 自定义控制逻辑
            if (controller->update_func) {
                controller->update_func();
            }
            break;
    }
    
    // 更新所有舵机位置
    for (uint8_t i = 0; i < controller->servo_count; i++) {
        Servo_Update(&controller->servos[i]);
    }
}
```

---

## 配置管理

### 配置文件格式 (JSON)
```json
{
  "platform": "STM32",
  "servos": [
    {
      "id": 0,
      "model": "ES08A",
      "timer": "TIM3",
      "channel": 1,
      "pin": "PA6",
      "initial_angle": 90,
      "step_angle": 5
    },
    {
      "id": 1,
      "model": "SG90",
      "timer": "TIM3",
      "channel": 2,
      "pin": "PA7",
      "initial_angle": 90,
      "step_angle": 5
    }
  ],
  "input_device": {
    "type": "encoder",
    "model": "EC11",
    "timer": "TIM4"
  },
  "control_mode": "MANUAL",
  "system_parameters": {
    "update_interval_ms": 50,
    "enable_debug": true
  }
}
```

### 参数验证机制
```c
/**
 * @brief 验证配置参数
 * @param config 配置结构体指针
 * @return 0有效, -1无效
 */
int Config_Validate(Servo_Config_t *config) {
    // 检查PWM频率(标准50Hz)
    if (config->pwm_frequency < 40 || config->pwm_frequency > 60) {
        return -1;
    }
    
    // 检查舵机型号
    if (!FindServoModel(config->servo_model)) {
        return -1;
    }
    
    // 检查角度范围
    if (config->min_angle >= config->max_angle) {
        return -1;
    }
    
    return 0;
}
```

---

## 扩展功能

### 云台控制(双舵机)
```c
typedef struct {
    Servo_t yaw_servo;      // 水平舵机
    Servo_t pitch_servo;     // 垂直舵机
} Gimbal_t;

/**
 * @brief 云台位置设置
 */
void Gimbal_SetPosition(Gimbal_t *gimbal, uint16_t yaw, uint16_t pitch) {
    Servo_SmoothMove(&gimbal->yaw_servo, yaw);
    Servo_SmoothMove(&gimbal->pitch_servo, pitch);
}
```

### 机械臂控制(多关节)
```c
typedef struct {
    Servo_t base_servo;      // 底座关节
    Servo_t shoulder_servo;   // 肩部关节
    Servo_t elbow_servo;      // 肘部关节
    Servo_t gripper_servo;    // 夹爪关节
} RobotArm_t;

/**
 * @brief 机械臂逆运动学
 */
void RobotArm_IK(RobotArm_t *arm, float x, float y, float z) {
    // 计算各关节角度
    // 更新舵机位置
    
    uint16_t base_angle = CalculateBaseAngle(x, y);
    uint16_t shoulder_angle = CalculateShoulderAngle(x, y, z);
    uint16_t elbow_angle = CalculateElbowAngle(x, y, z);
    
    Servo_SmoothMove(&arm->base_servo, base_angle);
    Servo_SmoothMove(&arm->shoulder_servo, shoulder_angle);
    Servo_SmoothMove(&arm->elbow_servo, elbow_angle);
}
```

### 传感器反馈控制
```c
typedef struct {
    ADC_HandleTypeDef *adc;  // ADC句柄
    float feedback_gain;     // 反馈增益
} ServoFeedback_t;

/**
 * @brief 传感器反馈控制
 */
void Servo_FeedbackControl(Servo_t *servo, ServoFeedback_t *feedback) {
    uint16_t adc_value = HAL_ADC_GetValue(feedback->adc);
    float actual_angle = (float)adc_value / 4095.0f * 180.0f;
    
    float error = servo->target_angle - actual_angle;
    uint16_t corrected_angle = servo->target_angle + 
                              (int16_t)(error * feedback->feedback_gain);
    
    Servo_SetAngle(servo, corrected_angle);
}
```

---

## 调试与诊断

### 诊断接口
```c
typedef struct {
    uint32_t total_moves;        // 总移动次数
    uint32_t error_count;         // 错误计数
    uint32_t max_response_time;   // 最大响应时间
    uint32_t avg_response_time;   // 平均响应时间
} Servo_Diagnostics_t;

/**
 * @brief 获取诊断信息
 */
void Servo_GetDiagnostics(Servo_t *servo, Servo_Diagnostics_t *diag) {
    // 收集诊断数据
}
```

### 调试输出
```c
/**
 * @brief 调试信息输出
 */
void Servo_DebugInfo(Servo_t *servo) {
    printf("Servo Status:\n");
    printf("  Model: %s\n", servo->params->model);
    printf("  Current Angle: %d\n", servo->current_angle);
    printf("  Target Angle: %d\n", servo->target_angle);
    printf("  Moving: %s\n", servo->is_moving ? "Yes" : "No");
}
```

---

## 错误处理

### 错误代码定义
```c
typedef enum {
    SERVO_OK = 0,
    SERVO_ERR_NULL_PTR = -1,
    SERVO_ERR_INVALID_PARAM = -2,
    SERVO_ERR_HARDWARE = -3,
    SERVO_ERR_TIMEOUT = -4,
    SERVO_ERR_ANGLE_LIMIT = -5
} Servo_Error_t;
```

### 错误处理机制
```c
/**
 * @brief 错误处理函数
 */
void Servo_ErrorHandler(Servo_Error_t error) {
    switch (error) {
        case SERVO_ERR_NULL_PTR:
            printf("Error: Null pointer\n");
            break;
        case SERVO_ERR_INVALID_PARAM:
            printf("Error: Invalid parameter\n");
            break;
        case SERVO_ERR_HARDWARE:
            printf("Error: Hardware fault\n");
            break;
        case SERVO_ERR_TIMEOUT:
            printf("Error: Operation timeout\n");
            break;
        case SERVO_ERR_ANGLE_LIMIT:
            printf("Error: Angle out of range\n");
            break;
        default:
            printf("Error: Unknown error\n");
            break;
    }
}
```

---

## 性能优化

### 定时器中断更新
```c
/**
 * @brief 定时器中断回调
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    static uint32_t last_update = 0;
    uint32_t current_time = HAL_GetTick();
    
    if (current_time - last_update >= UPDATE_INTERVAL_MS) {
        // 更新所有舵机位置
        for (uint8_t i = 0; i < servo_count; i++) {
            Servo_Update(&servos[i]);
        }
        last_update = current_time;
    }
}
```

### 内存优化
```c
/* 使用位域减少内存占用 */
typedef struct {
    Servo_Params_t *params;
    void *timer_handle;
    uint8_t channel : 4;        // 4位足够表示0-15通道
    uint8_t pin : 6;            // 6位足够表示0-63引脚
    uint8_t current_angle : 8;  // 8位足够表示0-255角度
    uint8_t target_angle : 8;
    uint8_t step_angle : 5;     // 5位足够表示0-31步进
    uint8_t is_moving : 1;      // 1位标志
} Servo_Optimized_t;
```

---

## 测试与验证

### 单元测试框架
```c
/**
 * @brief 舵机初始化测试
 */
void Test_ServoInit(void) {
    Servo_t servo;
    Servo_Params_t params = SERVO_ES08A;
    
    servo.params = &params;
    int result = Servo_Init(&servo);
    
    if (result == 0) {
        printf("Servo Init Test: PASSED\n");
    } else {
        printf("Servo Init Test: FAILED\n");
    }
}

/**
 * @brief 舵机角度设置测试
 */
void Test_ServoSetAngle(void) {
    Servo_t servo;
    Servo_Params_t params = SERVO_ES08A;
    
    servo.params = &params;
    Servo_Init(&servo);
    
    // 测试0°
    Servo_SetAngle(&servo, 0);
    if (servo.current_angle == 0) {
        printf("0° Test: PASSED\n");
    }
    
    // 测试90°
    Servo_SetAngle(&servo, 90);
    if (servo.current_angle == 90) {
        printf("90° Test: PASSED\n");
    }
    
    // 测试180°
    Servo_SetAngle(&servo, 180);
    if (servo.current_angle == 180) {
        printf("180° Test: PASSED\n");
    }
}
```

---

## 版本信息
- **版本号**: v2.0
- **创建日期**: 2026-03-24
- **最后更新**: 2026-03-24
- **作者**: Qoder Skill System

## 许可证
本Skill文档基于分层架构设计理念，可自由使用、修改和分发。欢迎在不同嵌入式平台间移植和优化。

## 变更日志
- v2.0 (2026-03-24): 重新设计为分层架构，实现平台无关性
- v1.0 (2026-03-24): 初始版本，基于STM32F407+ES08A实战项目

## 相关资源
- STM32 HAL库文档
- Arduino官方文档
- ESP32技术参考手册
- PWM舵机控制原理教程
- 嵌入式软件架构设计指南