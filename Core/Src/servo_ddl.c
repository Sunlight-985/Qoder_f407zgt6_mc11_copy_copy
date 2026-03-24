/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_ddl.c
  * @brief   Device Driver Layer for Servo Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the device driver layer for servo control.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "servo_ddl.h"
#include "servo_hal.h"
#include "system_config.h"
#include <stdio.h>
#include <string.h>

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/

/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/

/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/**
 * @brief Calculate CCR value from angle
 * @param servo Pointer to servo structure
 * @param angle Target angle
 * @return CCR value
 */
static uint16_t Servo_CalculateCCR(Servo_t *servo, uint16_t angle);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* Exported functions --------------------------------------------------------*/

/**
 * @brief Calculate CCR value from angle
 */
static uint16_t Servo_CalculateCCR(Servo_t *servo, uint16_t angle)
{
    if (!servo || !servo->params) {
        return SERVO_NEUTRAL_CCR;
    }

    uint32_t ccr_range = servo->params->max_pulse_us - servo->params->min_pulse_us;
    uint32_t angle_range = servo->params->max_angle - servo->params->min_angle;

    return servo->params->min_pulse_us +
           (angle * ccr_range / angle_range);
}

/**
 * @brief Initialize servo
 */
int Servo_Init(Servo_t *servo)
{
    if (!servo || !servo->params || !servo->timer_handle) {
        return SERVO_DDL_ERR_NULL_PTR;
    }

    /* Initialize PWM */
    PWM_Config_t pwm_cfg = {
        .timer_handle = servo->timer_handle,
        .channel = servo->channel,
        .frequency = PWM_FREQUENCY,
        .resolution = PWM_RESOLUTION,
        .initial_ccr = SERVO_NEUTRAL_CCR,
        .prescaler = 83,
        .period = 20000
    };

    if (HAL_PWM_Init(&pwm_cfg) != SERVO_HAL_OK) {
        return SERVO_DDL_ERR_HARDWARE;
    }

    /* Start PWM */
    if (HAL_PWM_Start(servo->timer_handle, servo->channel) != SERVO_HAL_OK) {
        return SERVO_DDL_ERR_HARDWARE;
    }

    /* Set to neutral position */
    servo->current_angle = SERVO_NEUTRAL_ANGLE;
    servo->target_angle = SERVO_NEUTRAL_ANGLE;
    Servo_SetAngle(servo, SERVO_NEUTRAL_ANGLE);

    /* Wait for servo to reach neutral position */
    System_Delay(500);

    servo->is_moving = 0;
    servo->last_update_time = System_GetTick();

    return SERVO_DDL_OK;
}

/**
 * @brief Set servo angle (0-180°)
 */
int Servo_SetAngle(Servo_t *servo, uint16_t angle)
{
    if (!servo || !servo->params) {
        return SERVO_DDL_ERR_NULL_PTR;
    }

    /* Angle clamping */
    if (angle < servo->params->min_angle) {
        angle = servo->params->min_angle;
    } else if (angle > servo->params->max_angle) {
        angle = servo->params->max_angle;
    }

    /* Calculate and set CCR value */
    uint16_t ccr = Servo_CalculateCCR(servo, angle);
    HAL_PWM_SetCCR(servo->timer_handle, servo->channel, ccr);

    servo->current_angle = angle;

    return SERVO_DDL_OK;
}

/**
 * @brief Smooth move to target angle
 */
int Servo_SmoothMove(Servo_t *servo, uint16_t target_angle)
{
    if (!servo || !servo->params) {
        return SERVO_DDL_ERR_NULL_PTR;
    }

    /* Update target angle */
    servo->target_angle = target_angle;

    if (servo->current_angle != servo->target_angle) {
        if (servo->current_angle < servo->target_angle) {
            servo->current_angle += servo->step_angle;
            if (servo->current_angle > servo->target_angle) {
                servo->current_angle = servo->target_angle;
            }
        } else {
            servo->current_angle -= servo->step_angle;
            if (servo->current_angle < servo->target_angle) {
                servo->current_angle = servo->target_angle;
            }
        }

        Servo_SetAngle(servo, servo->current_angle);
        servo->is_moving = 1;
        return 1; /* Moving */
    }

    servo->is_moving = 0;
    return 0; /* Complete */
}

/**
 * @brief Auto scan mode
 */
void Servo_AutoScan(Servo_t *servo, int8_t *direction)
{
    if (!servo || !servo->params || !direction) {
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
            *direction = 1;
        }
    }

    Servo_SetAngle(servo, servo->target_angle);
    servo->current_angle = servo->target_angle;
}

/**
 * @brief Update servo position (call in main loop or timer interrupt)
 */
void Servo_Update(Servo_t *servo)
{
    if (!servo) {
        return;
    }

    uint32_t current_time = System_GetTick();

    if (current_time - servo->last_update_time >= servo->params->move_delay_ms) {
        if (servo->current_angle != servo->target_angle) {
            Servo_SmoothMove(servo, servo->target_angle);
        }
        servo->last_update_time = current_time;
    }
}

/**
 * @brief Get current servo angle
 */
uint16_t Servo_GetAngle(Servo_t *servo)
{
    if (!servo) {
        return 0;
    }
    return servo->current_angle;
}

/**
 * @brief Get target servo angle
 */
uint16_t Servo_GetTargetAngle(Servo_t *servo)
{
    if (!servo) {
        return 0;
    }
    return servo->target_angle;
}

/**
 * @brief Check if servo is moving
 */
uint8_t Servo_IsMoving(Servo_t *servo)
{
    if (!servo) {
        return 0;
    }
    return servo->is_moving;
}

/**
 * @brief Get diagnostics information
 */
void Servo_GetDiagnostics(Servo_t *servo, Servo_Diagnostics_t *diag)
{
    if (!servo || !diag) {
        return;
    }

    /* Calculate average response time */
    if (servo->total_moves > 0) {
        diag->avg_response_time = servo->total_move_time / servo->total_moves;
    }

    diag->total_moves = servo->total_moves;
    diag->error_count = 0;
    diag->max_response_time = 0;
}

/**
 * @brief Reset diagnostics counters
 */
void Servo_ResetDiagnostics(Servo_t *servo)
{
    if (!servo) {
        return;
    }

    /* Reset all diagnostics counters would be stored in servo structure */
    /* For now, this is a placeholder */
}

/**
 * @brief Debug output servo status
 */
void Servo_DebugInfo(Servo_t *servo)
{
#if DEBUG_ENABLED && DEBUG_SERVO
    if (!servo) {
        printf("Servo Error: NULL pointer\r\n");
        return;
    }

    printf("=== Servo Status ===\r\n");
    printf("Model: %s\r\n", servo->params ? servo->params->model : "Unknown");
    printf("Current Angle: %d degrees\r\n", servo->current_angle);
    printf("Target Angle: %d degrees\r\n", servo->target_angle);
    printf("Step Angle: %d degrees\r\n", servo->step_angle);
    printf("Moving: %s\r\n", servo->is_moving ? "Yes" : "No");
    printf("===================\r\n");
#endif
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
