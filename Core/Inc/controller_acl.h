/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    controller_acl.h
  * @brief   Application Control Layer for System Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the application control layer for the system.
  * It implements high-level control logic independent of hardware and device details.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __CONTROLLER_ACL_H
#define __CONTROLLER_ACL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "servo_ddl.h"
#include "encoder_ddl.h"
#include <stdint.h>

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief System Mode Enumeration
 */
typedef enum {
    MODE_MANUAL = 0,       /* Manual mode */
    MODE_AUTO_SCAN,        /* Auto scan mode */
    MODE_SENSORS_FEEDBACK, /* Sensors feedback mode (reserved) */
    MODE_COORDINATED,      /* Coordinated mode (reserved) */
    MODE_CUSTOM            /* Custom mode (reserved) */
} SystemMode_t;

/**
 * @brief Controller Configuration Structure
 */
typedef struct {
    Servo_t *servo;               /* Pointer to servo object */
    Encoder_t *encoder;           /* Pointer to encoder object */
    void *led_handle;             /* LED handle (LED_Config_t *) */
    SystemMode_t current_mode;    /* Current system mode */
    int8_t scan_direction;        /* Scan direction (1: increase, -1: decrease) */
    uint8_t button_pressed_flag;  /* Button long press flag */
    uint32_t button_press_start_time;  /* Button press start time */
    uint32_t last_led_toggle_time;     /* Last LED toggle time */
    uint32_t last_status_time;         /* Last status output time */
    uint32_t last_move_time;           /* Last servo move time */
} Controller_t;

/**
 * @brief Controller Diagnostics Structure
 */
typedef struct {
    uint32_t total_loop_count;    /* Total loop iterations */
    uint32_t mode_switch_count;   /* Mode switch count */
    uint32_t button_press_count;  /* Button press count */
    uint32_t servo_move_count;    /* Servo move count */
} Controller_Diagnostics_t;

/**
 * @brief Error codes for ACL operations
 */
typedef enum {
    CONTROLLER_OK = 0,
    CONTROLLER_ERR_NULL_PTR = -1,
    CONTROLLER_ERR_INVALID_PARAM = -2,
    CONTROLLER_ERR_NOT_INITIALIZED = -3
} Controller_Error_t;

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
 * @brief Initialize controller
 * @param ctrl Pointer to controller structure
 * @return CONTROLLER_OK on success, error code on failure
 */
int Controller_Init(Controller_t *ctrl);

/**
 * @brief Update controller (call in main loop)
 * @param ctrl Pointer to controller structure
 */
void Controller_Update(Controller_t *ctrl);

/**
 * @brief Handle encoder input
 * @param ctrl Pointer to controller structure
 */
void Controller_HandleEncoder(Controller_t *ctrl);

/**
 * @brief Handle button input
 * @param ctrl Pointer to controller structure
 */
void Controller_HandleButton(Controller_t *ctrl);

/**
 * @brief Update servo control
 * @param ctrl Pointer to controller structure
 */
void Controller_UpdateServo(Controller_t *ctrl);

/**
 * @brief Update LED status
 * @param ctrl Pointer to controller structure
 */
void Controller_UpdateLED(Controller_t *ctrl);

/**
 * @brief Output system status via UART
 * @param ctrl Pointer to controller structure
 */
void Controller_OutputStatus(Controller_t *ctrl);

/**
 * @brief Switch system mode
 * @param ctrl Pointer to controller structure
 * @param new_mode Target mode
 * @return CONTROLLER_OK on success, error code on failure
 */
int Controller_SwitchMode(Controller_t *ctrl, SystemMode_t new_mode);

/**
 * @brief Get current system mode
 * @param ctrl Pointer to controller structure
 * @return Current system mode
 */
SystemMode_t Controller_GetMode(Controller_t *ctrl);

/**
 * @brief Get diagnostics information
 * @param ctrl Pointer to controller structure
 * @param diag Pointer to diagnostics structure
 */
void Controller_GetDiagnostics(Controller_t *ctrl, Controller_Diagnostics_t *diag);

/**
 * @brief Reset diagnostics counters
 * @param ctrl Pointer to controller structure
 */
void Controller_ResetDiagnostics(Controller_t *ctrl);

/**
 * @brief Debug output controller status
 * @param ctrl Pointer to controller structure
 */
void Controller_DebugInfo(Controller_t *ctrl);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __CONTROLLER_ACL_H */
