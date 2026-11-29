/**
 * QMI8658A 6-axis IMU driver — SCAFFOLD (Toy Edition)
 *
 * Purpose: provide a compile-clean starting point to replace the MPU6050 in the
 * LiteWing "Toy Edition" BOM (robu.in ~₹135 vs ~₹386 for MPU6050).
 *
 * STATUS: SCAFFOLD ONLY. This file builds as a standalone component but is NOT
 * yet wired into the Crazyflie IMU abstraction (driver.c / IMU device list) or
 * the Kalman/EKF input path. See CHANGELOG.md "Firmware" and README.md
 * "FIRMWARE TODO" for the integration steps a developer must finish and verify
 * on hardware before flight.
 *
 * Register map and settings are based on QST QMI8658 datasheet Rev A;
 * confirm the exact register set against hardware/datasheet/QMI8658A before use.
 */
#ifndef __QMI8658_H__
#define __QMI8658_H__

#include <stdint.h>
#include <stdbool.h>
#include "i2cdev.h"

/* I2C slave address (SA0 tied high => 0x6A; SA0 low => 0x6B). */
#define QMI8658A_DEFAULT_ADDRESS        0x6A

/* Register map */
#define QMI8658_REG_WHO_AM_I            0x00   /* = 0x05 on QMI8658A */
#define QMI8658_REG_REVISION_ID         0x01
#define QMI8658_REG_CTRL1               0x02
#define QMI8658_REG_CTRL2               0x03   /* Accelerometer control */
#define QMI8658_REG_CTRL3               0x04   /* Gyroscope control */
#define QMI8658_REG_CTRL5               0x06
#define QMI8658_REG_CTRL9               0x07   /* Command register */
#define QMI8658_REG_STATUSINT           0x2D
#define QMI8658_REG_TEMP_L              0x33
#define QMI8658_REG_AX_L                0x35   /* Accel X LSB..Az MSB 0x35..0x3A */
#define QMI8658_REG_GX_L                0x3B   /* Gyro  X LSB..Gz MSB 0x3B..0x40 */

#define QMI8658_CHIP_ID                 0x05

/* CTRL2 (accel): bit0 aEnable, bits2-3 aRange, bits4-6 aODR */
#define QMI8658_CTRL2_A_ENABLE          (1 << 0)
#define QMI8658_ACCEL_RANGE_8G          (2 << 2)
#define QMI8658_ACCEL_ODR_1000HZ        (4 << 4)

/* CTRL3 (gyro): bit0 gEnable, bits2-4 gRange, bits5-7 gODR */
#define QMI8658_CTRL3_G_ENABLE          (1 << 0)
#define QMI8658_GYRO_RANGE_512DPS       (4 << 2)
#define QMI8658_GYRO_ODR_1000HZ         (4 << 5)

typedef struct {
  int16_t x;
  int16_t y;
  int16_t z;
} qmi8658Raw_t;

bool qmi8658Init(I2C_Dev *i2cPort);
bool qmi8658Test(void);
bool qmi8658TestConnection(void);
bool qmi8658GetAccelerometer(int16_t *ax, int16_t *ay, int16_t *az);
bool qmi8658GetGyroscope(int16_t *gx, int16_t *gy, int16_t *gz);
bool qmi8658GetRawData(qmi8658Raw_t *accel, qmi8658Raw_t *gyro);
bool qmi8658ReadReg8(uint8_t reg, uint16_t len, uint8_t *buf);
bool qmi8658WriteReg8(uint8_t reg, uint16_t len, uint8_t *buf);

#endif /* __QMI8658_H__ */
