/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_params.c
  * @brief   Servo Parameters Database
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides pre-defined servo parameters for common servo models.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "servo_params.h"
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

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* Exported functions --------------------------------------------------------*/

/* Pre-defined Servo Parameters */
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

Servo_Params_t SERVO_HS422 = {
    .model = "HS-422",
    .min_pulse_us = 600,
    .max_pulse_us = 2400,
    .neutral_pulse_us = 1500,
    .min_angle = 0,
    .max_angle = 180,
    .speed_deg_per_sec = 60,
    .move_delay_ms = 20
};

Servo_Params_t SERVO_S3003 = {
    .model = "S3003",
    .min_pulse_us = 500,
    .max_pulse_us = 2500,
    .neutral_pulse_us = 1500,
    .min_angle = 0,
    .max_angle = 180,
    .speed_deg_per_sec = 60,
    .move_delay_ms = 20
};

/**
 * @brief Find servo parameters by model name
 */
Servo_Params_t* Servo_FindModel(const char *model_name)
{
    if (!model_name) {
        return NULL;
    }

    if (strcmp(model_name, "ES08A") == 0) {
        return &SERVO_ES08A;
    } else if (strcmp(model_name, "SG90") == 0) {
        return &SERVO_SG90;
    } else if (strcmp(model_name, "MG996R") == 0) {
        return &SERVO_MG996R;
    } else if (strcmp(model_name, "HS-422") == 0) {
        return &SERVO_HS422;
    } else if (strcmp(model_name, "S3003") == 0) {
        return &SERVO_S3003;
    }

    return NULL;
}

/**
 * @brief Validate servo parameters
 */
uint8_t Servo_ValidateParams(Servo_Params_t *params)
{
    if (!params) {
        return 0;
    }

    /* Check pulse width range */
    if (params->min_pulse_us >= params->max_pulse_us) {
        return 0;
    }
    if (params->min_pulse_us < 400 || params->max_pulse_us > 2600) {
        return 0;
    }

    /* Check angle range */
    if (params->min_angle >= params->max_angle) {
        return 0;
    }
    if (params->max_angle > 270) {
        return 0;
    }

    /* Check neutral pulse width */
    if (params->neutral_pulse_us <= params->min_pulse_us ||
        params->neutral_pulse_us >= params->max_pulse_us) {
        return 0;
    }

    /* Check speed */
    if (params->speed_deg_per_sec == 0) {
        return 0;
    }

    /* Check move delay */
    if (params->move_delay_ms == 0) {
        return 0;
    }

    return 1;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
