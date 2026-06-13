/*
 * vl53l0x.h
 *
 *  Created on: Jun 9, 2026
 *      Author: windows
 */

/*
 * vl53l0x.h
 *
 *  Created on: Jun 9, 2026
 *      Author: windows
 */

#ifndef TOF_H
#define TOF_H

#include "stm32f1xx_hal.h"

/* ── I2C Address ──────────────────────RawPacket───────────────────────────────────── */
#define VL53L0X_ADDR        (0x29 << 1)   // Default I2C address (8-bit HAL format)

/* ── Register Map (subset needed for single-shot ranging) ────────────────── */
#define VL53_REG_SYSRANGE_START             0x00
#define VL53_REG_RESULT_RANGE_STATUS        0x14
#define VL53_REG_RESULT_RANGE_MM_HIGH       0x1E
#define VL53_REG_RESULT_RANGE_MM_LOW        0x1F
#define VL53_REG_SYSTEM_SEQUENCE_CONFIG     0x01
#define VL53_REG_VHV_CONFIG_PAD_SCL_SDA    0x89
#define VL53_REG_SPAD_CONFIG                0x44
#define VL53_REG_POWER_MANAGEMENT          0x80

/* ── Return codes ────────────────────────────────────────────────────────── */
#define VL53L0X_OK          0
#define VL53L0X_ERR        -1
#define VL53L0X_TIMEOUT    -2

/* ── Public API ──────────────────────────────────────────────────────────── */

/**
 * @brief  Initialize the VL53L0X sensor over I2C.
 * @param  hi2c  Pointer to the I2C handle configured in CubeMX (e.g. &hi2c1).
 * @retval VL53L0X_OK on success, VL53L0X_ERR on failure.
 */
int8_t VL53L0X_Init(I2C_HandleTypeDef *hi2c);

/**
 * @brief  Perform a single-shot range measurement.
 * @retval Distance in millimetres (uint16_t).
 *         Returns 0xFFFF if measurement failed or timed out.
 */
uint32_t VL53L0X_GetDistanceMM(void);

#endif /* VL53L0X_H */ /* INC_VL53L0X_H_ */
