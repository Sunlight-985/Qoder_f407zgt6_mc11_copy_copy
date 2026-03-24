/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_ddl.h
  * @brief   Device Driver Layer for Servo Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the device driver layer for servo control.
  * It implements servo-specific logic independent of hardware platform.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SERVO_DDL_H
#define __SERVO_DDL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "servo_hal.h"
#include <stdint.h>

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief Servo Parameters Structure
 */
typedef struct {
    const char *model;              /* Servo model name */
    uint16_t min_pulse_us;          /* Minimum pulse width (0.5ms = 500) */
    uint16_t max_pulse_us;          /* Maximum pulse width (2.5ms = 2500) */
    uint16_t neutral_pulse_us;      /* Neutral pulse width (1.5ms = 1500) */
    uint16_t min_angle;             /* Minimum angle (0°) */
    uint16_t max_angle;             /* Maximum angle (180°) */
    uint16_t speed_deg_per_sec;     /* Speed in degrees per second */
    uint16_t move_delay_ms;         /* Delay between moves (ms) */
} Servo_Params_t;

/**
 * @brief Servo Control Structure
 */
typedef struct {
    Servo_Params_t *params;        /* Pointer to servo parameters */
    void *timer_handle;            /* Timer handle for PWM */
    uint32_t channel;              /* PWM channel */
    uint16_t current_angle;        /* Current angle */
    uint16_t target_angle;         /* Target angle */
    uint16_t step_angle;           /* Step angle for smooth movement */
    uint8_t is_moving;             /* Moving status flag */
    uint32_t last_update_time;     /* Last update time */
    uint32_t total_moves;          /* Total move count for diagnostics */
    uint32_t total_move_time;      /* Total move time for diagnostics */
} Servo_t;

/**
 * @brief Servo Diagnostics Structure
 */
typedef struct {
    uint32_t total_moves;          /* Total move count */
    uint32_t error_count;          /* Error count */
    uint32_t max_response_time;    /* Maximum response time */
    uint32_t avg_response_time;    /* Average response time */
    uint32_t total_move_time;      /* Total move time */
} Servo_Diagnostics_t;

/**
 * @brief Error codes for DDL operations
 */
typedef enum {
    SERVO_DDL_OK = 0,
    SERVO_DDL_ERR_NULL_PTR = -1,
    SERVO_DDL_ERR_INVALID_PARAM = -2,
    SERVO_DDL_ERR_HARDWARE = -3,
    SERVO_DDL_ERR_TIMEOUT = -4,
    SERVO_DDL_ERR_ANGLE_LIMIT = -5,
    SERVO_DDL_ERR_NOT_INITIALIZED = -6
} Servo_DDL_Error_t;

/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/

/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/

/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief Initialize servo
 * @param servo Pointer to servo structure
 * @return SERVO_DDL_OK on success, error code on failure
 */
int Servo_Init(Servo_t *servo);

/**
 * @brief Set servo angle (0-180°)
 * @param servo Pointer to servo structure
 * @param angle Target angle
 * @return SERVO_DDL_OK on success, error code on failure
 */
int Servo_SetAngle(Servo_t *servo, uint16_t angle);

/**
 * @brief Smooth move to target angle
 * @param servo Pointer to servo structure
 * @param target_angle Target angle
 * @return 0 if move complete, 1 if moving, error code on failure
 */
int Servo_SmoothMove(Servo_t *servo, uint16_t target_angle);

/**
 * @brief Auto scan mode
 * @param servo Pointer to servo structure
 * @param direction Pointer to scan direction (1: increase, -1: decrease)
 */
void Servo_AutoScan(Servo_t *servo, int8_t *direction);

/**
 * @brief Update servo position (call in main loop or timer interrupt)
 * @param servo Pointer to servo structure
 */
void Servo_Update(Servo_t *servo);

/**
 * @brief Get current servo angle
 * @param servo Pointer to servo structure
 * @return Current angle
 */
uint16_t Servo_GetAngle(Servo_t *servo);

/**
 * @brief Get target servo angle
 * @param servo Pointer to servo structure
 * @return Target angle
 */
uint16_t Servo_GetTargetAngle(Servo_t *servo);

/**
 * @brief Check if servo is moving
 * @param servo Pointer to servo structure
 * @return 1 if moving, 0 if stopped
 */
uint8_t Servo_IsMoving(Servo_t *servo);

/**
 * @brief Get diagnostics information
 * @param servo Pointer to servo structure
 * @param diag Pointer to diagnostics structure
 */
void Servo_GetDiagnostics(Servo_t *servo, Servo_Diagnostics_t *diag);

/**
 * @brief Reset diagnostics counters
 * @param servo Pointer to servo structure
 */
void Servo_ResetDiagnostics(Servo_t *servo);

/**
 * @brief Debug output servo status
 * @param servo Pointer to servo structure
 */
void Servo_DebugInfo(Servo_t *servo);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_DDL_H */
