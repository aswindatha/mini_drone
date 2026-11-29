/**
 * QMI8658A 6-axis IMU driver — SCAFFOLD implementation (Toy Edition).
 * See qmi8658.h header for status/TODO. This compiles as a standalone
 * component; it is intentionally NOT registered into the Crazyflie IMU
 * device list yet, so the existing MPU6050 build stays green.
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "i2cdev.h"
#include "qmi8658.h"

#define DEBUG_MODULE "QMI8658"
#include "debug_cf.h"

static uint8_t devAddr;
static I2C_Dev *I2Cx;
static bool isInit;

bool qmi8658ReadReg8(uint8_t reg, uint16_t len, uint8_t *buf)
{
  return i2cdevReadReg8(I2Cx, devAddr, reg, len, buf);
}

bool qmi8658WriteReg8(uint8_t reg, uint16_t len, uint8_t *buf)
{
  return i2cdevWriteReg8(I2Cx, devAddr, reg, len, buf);
}

static bool write8(uint8_t reg, uint8_t val)
{
  return i2cdevWriteReg8(I2Cx, devAddr, reg, 1, &val);
}

bool qmi8658Init(I2C_Dev *i2cPort)
{
  if (isInit) {
    return true;
  }
  I2Cx = i2cPort;
  devAddr = QMI8658A_DEFAULT_ADDRESS;
  isInit = true;
  return true;
}

bool qmi8658TestConnection(void)
{
  uint8_t id = 0;
  if (!isInit) {
    return false;
  }
  if (!qmi8658ReadReg8(QMI8658_REG_WHO_AM_I, 1, &id)) {
    return false;
  }
  return (id == QMI8658_CHIP_ID);
}

bool qmi8658Configure(void)
{
  /* Enable address auto-increment (CTRL1 bit7). */
  if (!write8(QMI8658_REG_CTRL1, 0x80)) return false;
  vTaskDelay(M2T(2));

  /* Accelerometer: enable, +/-8g, 1kHz. */
  if (!write8(QMI8658_REG_CTRL2,
              QMI8658_CTRL2_A_ENABLE | QMI8658_ACCEL_RANGE_8G | QMI8658_ACCEL_ODR_1000HZ))
    return false;

  /* Gyroscope: enable, +/-512dps, 1kHz. */
  if (!write8(QMI8658_REG_CTRL3,
              QMI8658_CTRL3_G_ENABLE | QMI8658_GYRO_RANGE_512DPS | QMI8658_GYRO_ODR_1000HZ))
    return false;

  vTaskDelay(M2T(2));
  return true;
}

bool qmi8658GetRawData(qmi8658Raw_t *accel, qmi8658Raw_t *gyro)
{
  uint8_t buf[12];
  if (!isInit) {
    return false;
  }
  if (!qmi8658ReadReg8(QMI8658_REG_AX_L, 12, buf)) {
    return false;
  }
  if (accel) {
    accel->x = (int16_t)((buf[1] << 8) | buf[0]);
    accel->y = (int16_t)((buf[3] << 8) | buf[2]);
    accel->z = (int16_t)((buf[5] << 8) | buf[4]);
  }
  if (gyro) {
    gyro->x = (int16_t)((buf[7] << 8) | buf[6]);
    gyro->y = (int16_t)((buf[9] << 8) | buf[8]);
    gyro->z = (int16_t)((buf[11] << 8) | buf[10]);
  }
  return true;
}

bool qmi8658GetAccelerometer(int16_t *ax, int16_t *ay, int16_t *az)
{
  uint8_t buf[6];
  if (!isInit) {
    return false;
  }
  if (!qmi8658ReadReg8(QMI8658_REG_AX_L, 6, buf)) {
    return false;
  }
  if (ax) *ax = (int16_t)((buf[1] << 8) | buf[0]);
  if (ay) *ay = (int16_t)((buf[3] << 8) | buf[2]);
  if (az) *az = (int16_t)((buf[5] << 8) | buf[4]);
  return true;
}

bool qmi8658GetGyroscope(int16_t *gx, int16_t *gy, int16_t *gz)
{
  uint8_t buf[6];
  if (!isInit) {
    return false;
  }
  if (!qmi8658ReadReg8(QMI8658_REG_GX_L, 6, buf)) {
    return false;
  }
  if (gx) *gx = (int16_t)((buf[1] << 8) | buf[0]);
  if (gy) *gy = (int16_t)((buf[3] << 8) | buf[2]);
  if (gz) *gz = (int16_t)((buf[5] << 8) | buf[4]);
  return true;
}

bool qmi8658Test(void)
{
  if (!isInit) {
    return false;
  }
  return qmi8658TestConnection();
}
