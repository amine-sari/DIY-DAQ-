/*
 * vl53l0x.c
 *
 *  Created on: Jun 9, 2026
 *      Author: windows
 */

/*
 * vl53l0x.c
 *
 *  Created on: Jun 9, 2026
 *      Author: windows
 */

#include "TOF.h"

/* ── Private handle ──────────────────────────────────────────────────────── */
static I2C_HandleTypeDef *vl53_i2c;

/* ── Private helpers ─────────────────────────────────────────────────────── */

static HAL_StatusTypeDef WriteReg(uint8_t reg, uint8_t value) {
    uint8_t buf[2] = { reg, value };
    return HAL_I2C_Master_Transmit(vl53_i2c, VL53L0X_ADDR, buf, 2, 100);
}

static HAL_StatusTypeDef ReadReg(uint8_t reg, uint8_t *data, uint8_t len) {
    if (HAL_I2C_Master_Transmit(vl53_i2c, VL53L0X_ADDR, &reg, 1, 100) != HAL_OK)
        return HAL_ERROR;
    return HAL_I2C_Master_Receive(vl53_i2c, VL53L0X_ADDR, data, len, 100);
}

/* ── Public functions ────────────────────────────────────────────────────── */

int8_t VL53L0X_Init(I2C_HandleTypeDef *hi2c) {
    vl53_i2c = hi2c;

    /* 1. Check device is reachable */
    if (HAL_I2C_IsDeviceReady(vl53_i2c, VL53L0X_ADDR, 3, 100) != HAL_OK)
        return VL53L0X_ERR;

    /* 2. Mandatory boot sequence from ST API */
    WriteReg(VL53_REG_POWER_MANAGEMENT,        0x01);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x00,                              0x00);
    WriteReg(0xFF,                              0x00);
    WriteReg(0x09,                              0x00);
    WriteReg(0x10,                              0x00);
    WriteReg(0x11,                              0x00);
    WriteReg(0x24,                              0x01);
    WriteReg(0x25,                              0xFF);
    WriteReg(0x75,                              0x00);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x4E,                              0x2C);
    WriteReg(0x48,                              0x00);
    WriteReg(0x30,                              0x20);
    WriteReg(0xFF,                              0x00);
    WriteReg(0x30,                              0x09);
    WriteReg(0x54,                              0x00);
    WriteReg(0x31,                              0x04);
    WriteReg(0x32,                              0x03);
    WriteReg(0x40,                              0x83);
    WriteReg(0x46,                              0x25);
    WriteReg(0x60,                              0x00);
    WriteReg(0x27,                              0x00);
    WriteReg(0x50,                              0x06);
    WriteReg(0x51,                              0x00);
    WriteReg(0x52,                              0x96);
    WriteReg(0x56,                              0x08);
    WriteReg(0x57,                              0x30);
    WriteReg(0x61,                              0x00);
    WriteReg(0x62,                              0x00);
    WriteReg(0x64,                              0x00);
    WriteReg(0x65,                              0x00);
    WriteReg(0x66,                              0xA0);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x22,                              0x32);
    WriteReg(0x47,                              0x14);
    WriteReg(0x49,                              0xFF);
    WriteReg(0x4A,                              0x00);
    WriteReg(0xFF,                              0x00);
    WriteReg(0x7A,                              0x0A);
    WriteReg(0x7B,                              0x00);
    WriteReg(0x78,                              0x21);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x23,                              0x34);
    WriteReg(0x42,                              0x00);
    WriteReg(0x44,                              0xFF);
    WriteReg(0x45,                              0x26);
    WriteReg(0x46,                              0x05);
    WriteReg(0x40,                              0x40);
    WriteReg(0x0E,                              0x06);
    WriteReg(0x20,                              0x1A);
    WriteReg(0x43,                              0x40);
    WriteReg(0xFF,                              0x00);
    WriteReg(0x34,                              0x03);
    WriteReg(0x35,                              0x44);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x31,                              0x04);
    WriteReg(0x4B,                              0x09);
    WriteReg(0x4C,                              0x05);
    WriteReg(0x4D,                              0x04);
    WriteReg(0xFF,                              0x00);
    WriteReg(0x44,                              0x00);
    WriteReg(0x45,                              0x20);
    WriteReg(0x47,                              0x08);
    WriteReg(0x48,                              0x28);
    WriteReg(0x67,                              0x00);
    WriteReg(0x70,                              0x04);
    WriteReg(0x71,                              0x01);
    WriteReg(0x72,                              0xFE);
    WriteReg(0x76,                              0x00);
    WriteReg(0x77,                              0x00);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x0D,                              0x01);
    WriteReg(0xFF,                              0x00);
    WriteReg(VL53_REG_POWER_MANAGEMENT,        0x01);
    WriteReg(0x01,                              0xF8);
    WriteReg(0xFF,                              0x01);
    WriteReg(0x8E,                              0x01);
    WriteReg(0x00,                              0x01);
    WriteReg(0xFF,                              0x00);
    WriteReg(VL53_REG_POWER_MANAGEMENT,        0x00);

    /* 3. Set measurement timing budget (~33 ms, good balance of speed/accuracy) */
    WriteReg(VL53_REG_SYSTEM_SEQUENCE_CONFIG,  0xE8);

    return VL53L0X_OK;
}

uint32_t VL53L0X_GetDistanceMM(void) {
    uint8_t status;
    uint8_t raw[2];
    uint16_t timeout = 0;

    /* 1. Trigger a single-shot measurement */
    WriteReg(VL53_REG_SYSRANGE_START, 0x01);

    /* 2. Wait until the measurement is ready (bit 0 of status register clears) */
    do {
        HAL_Delay(1);
        if (ReadReg(VL53_REG_RESULT_RANGE_STATUS, &status, 1) != HAL_OK)
            return 0xFFFF;
        timeout++;
        if (timeout > 100)
            return 0xFFFF; // Timeout after ~100 ms
    } while (!(status & 0x01));

    /* 3. Read the 16-bit result (big-endian: high byte first) */
    if (ReadReg(VL53_REG_RESULT_RANGE_MM_HIGH, raw, 2) != HAL_OK)
        return 0xFFFF;

    uint16_t distance = ((uint16_t)raw[0] << 8) | raw[1];

    return (distance -2)  ;
}
