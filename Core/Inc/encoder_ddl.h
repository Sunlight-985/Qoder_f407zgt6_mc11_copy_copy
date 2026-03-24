/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    encoder_ddl.h
  * @brief   Device Driver Layer for Rotary Encoder
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the device driver layer for rotary encoder.
  * It implements encoder-specific logic independent of hardware platform.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __ENCODER_DDL_H
#define __ENCODER_DDL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "encoder_hal.h"
#include <stdint.h>

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief Encoder Control Structure
 */
typedef struct {
    void *timer_handle;            /* Timer handle for encoder */
    void *button_port;             /* GPIO port for button */
    uint16_t button_pin;           /* GPIO pin for button */
    int16_t current_value;         /* Current counter value */
    int16_t last_value;            /* Last counter value */
    int16_t delta;                 /* Delta value */
    uint8_t button_state;           /* Current button state */
    uint8_t last_button_state;     /* Last button state */
    uint8_t button_changed;        /* Button state changed flag */
} Encoder_t;

/**
 * @brief Encoder Diagnostics Structure
 */
typedef struct {
    uint32_t total_rotations;      /* Total rotation count */
    uint32_t button_press_count;   /* Button press count */
    uint32_t error_count;          /* Error count */
} Encoder_Diagnostics_t;

/**
 * @brief Error codes for DDL operations
 */
typedef enum {
    ENCODER_DDL_OK = 0,
    ENCODER_DDL_ERR_NULL_PTR = -1,
    ENCODER_DDL_ERR_INVALID_PARAM = -2,
    ENCODER_DDL_ERR_HARDWARE = -3,
    ENCODER_DDL_ERR_NOT_INITIALIZED = -4
} Encoder_DDL_Error_t;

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
 * @brief Initialize encoder
 * @param encoder Pointer to encoder structure
 * @return ENCODER_DDL_OK on success, error code on failure
 */
int Encoder_Init(Encoder_t *encoder);

/**
 * @brief Read encoder value
 * @param encoder Pointer to encoder structure
 * @return Current counter value
 */
int16_t Encoder_Read(Encoder_t *encoder);

/**
 * @brief Get encoder delta value
 * @param encoder Pointer to encoder structure
 * @return Delta value (current - last)
 */
int16_t Encoder_GetDelta(Encoder_t *encoder);

/**
 * @brief Read encoder button state
 * @param encoder Pointer to encoder structure
 * @return Button state (0 = pressed, 1 = released)
 */
uint8_t Encoder_ReadButton(Encoder_t *encoder);

/**
 * @brief Check if button state changed
 * @param encoder Pointer to encoder structure
 * @return 1 if changed, 0 if not changed
 */
uint8_t Encoder_ButtonChanged(Encoder_t *encoder);

/**
 * @brief Check if button is pressed
 * @param encoder Pointer to encoder structure
 * @return 1 if pressed, 0 if released
 */
uint8_t Encoder_IsButtonPressed(Encoder_t *encoder);

/**
 * @brief Update encoder (call in main loop)
 * @param encoder Pointer to encoder structure
 */
void Encoder_Update(Encoder_t *encoder);

/**
 * @brief Reset encoder counter
 * @param encoder Pointer to encoder structure
 */
void Encoder_Reset(Encoder_t *encoder);

/**
 * @brief Get diagnostics information
 * @param encoder Pointer to encoder structure
 * @param diag Pointer to diagnostics structure
 */
void Encoder_GetDiagnostics(Encoder_t *encoder, Encoder_Diagnostics_t *diag);

/**
 * @brief Reset diagnostics counters
 * @param encoder Pointer to encoder structure
 */
void Encoder_ResetDiagnostics(Encoder_t *encoder);

/**
 * @brief Debug output encoder status
 * @param encoder Pointer to encoder structure
 */
void Encoder_DebugInfo(Encoder_t *encoder);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __ENCODER_DDL_H */
