/*
 * BME.c
 *
 *  Created on: Jun 2, 2026
 *      Author: windows
 */
#include "BME.h"

#define ADDR (0x76 << 1)

static int32_t  t_fine;
static uint16_t T1; static int16_t T2, T3;
static uint8_t  H1, H3; static int16_t H2, H4, H5; static int8_t H6;

static void wr(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t val) {
    uint8_t b[2] = {reg, val};
    HAL_I2C_Master_Transmit(hi2c, ADDR, b, 2, HAL_MAX_DELAY);
}

static void rd(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t *dst, uint8_t len) {
    HAL_I2C_Master_Transmit(hi2c, ADDR, &reg, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive (hi2c, ADDR, dst,  len, HAL_MAX_DELAY);
}

void BME_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t c[7];
    wr(hi2c, 0xF2, 0x01);
    wr(hi2c, 0xF4, 0x27);
    rd(hi2c, 0x88, c, 6);
    T1 = (uint16_t)(c[1]<<8|c[0]);
    T2 = (int16_t) (c[3]<<8|c[2]);
    T3 = (int16_t) (c[5]<<8|c[4]);
    rd(hi2c, 0xA1, &H1, 1);
    rd(hi2c, 0xE1, c, 7);
    H2 = (int16_t)(c[1]<<8|c[0]);
    H3 = c[2];
    H4 = (int16_t)((int8_t)c[3]*16 | (c[4]&0x0F));
    H5 = (int16_t)((int8_t)c[5]*16 | (c[4]>>4));
    H6 = (int8_t)c[6];
}

int BME_Read(I2C_HandleTypeDef *hi2c) {
    uint8_t r[8];
    rd(hi2c, 0xF7, r, 8);

    /* temperature → t_fine */
    int32_t aT = (int32_t)((uint32_t)r[3]<<12 | (uint32_t)r[4]<<4 | r[5]>>4);
    int32_t v1 = (((aT>>3) - ((int32_t)T1<<1)) * (int32_t)T2) >> 11;
    int32_t v2 = (((((aT>>4) - (int32_t)T1) * ((aT>>4) - (int32_t)T1)) >> 12) * (int32_t)T3) >> 14;
    t_fine = v1 + v2;

    /* humidity */
    int32_t aH = (int32_t)((uint32_t)r[6]<<8 | r[7]);
    int32_t x = t_fine - (int32_t)76800;
    x = (((aH<<14) - ((int32_t)H4<<20) - ((int32_t)H5*x) + (int32_t)16384) >> 15) *
        (((((((x * (int32_t)H6) >> 10) *
             (((x * (int32_t)H3) >> 11) + (int32_t)32768)) >> 10) +
            (int32_t)2097152) * (int32_t)H2 + (int32_t)8192) >> 14);
    x = x - (((((x>>15) * (x>>15)) >> 7) * (int32_t)H1) >> 4);
    if (x < 0)          x = 0;
    if (x > 419430400)  x = 419430400;
    uint32_t hum = (uint32_t)(x >> 12);

   return hum/1024;
}
