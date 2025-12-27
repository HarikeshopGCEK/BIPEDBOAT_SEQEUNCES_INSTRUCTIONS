/*
  Robokits Arduino USB / Bluetooth 18 Servo Controller
  ANGLE-BASED USER CODE VERSION

  - Flash ONLY the master Arduino (UNO)
  - Slave AVR handles PWM internally
  - You control servos using ANGLES (0–180 degrees)
*/

#include <Wire.h>

/* ---------------- I2C ADDRESSES ---------------- */
#define servo1  (16 >> 1)
#define servo2  (18 >> 1)

/* ---------------- CONSTANTS ---------------- */
#define UART_BAUD_RATE 115200
#define LED 13

/* ---------------- GLOBALS ---------------- */
char LEDState = 0;

/* ---------------- FUNCTION DECLARATIONS ---------------- */
void I2C_SERVOSET(unsigned char servo_num, unsigned int servo_pos);
void I2C_SERVOMIN(unsigned char servo_num, unsigned int servo_pos);
void I2C_SERVOMAX(unsigned char servo_num, unsigned int servo_pos);
void I2C_SERVOOFFSET(unsigned char servo_num, int value);
void I2C_SERVOREVERSE(unsigned char servo_num, unsigned char servo_dir);
char I2C_SERVOEND(void);
void LEDToggle(void);

/* ======================================================
   ANGLE → PULSE CONVERSION
   ====================================================== */
int angleToPulse(int angle)
{
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;

    // 0° → 500 µs
    // 90° → 1500 µs
    // 180° → 2500 µs
    return map(angle, 0, 180, 500, 2500);
}

/* ======================================================
   SET ALL SERVOS USING ANGLES
   ====================================================== */
void ServoSetAllAngle(
    int A1, int A2, int A3, int A4, int A5, int A6,
    int A7, int A8, int A9, int A10, int A11, int A12,
    int A13, int A14, int A15, int A16, int A17, int A18)
{
    I2C_SERVOSET(1,  angleToPulse(A1));
    I2C_SERVOSET(2,  angleToPulse(A2));
    I2C_SERVOSET(3,  angleToPulse(A3));
    I2C_SERVOSET(4,  angleToPulse(A4));
    I2C_SERVOSET(5,  angleToPulse(A5));
    I2C_SERVOSET(6,  angleToPulse(A6));
    I2C_SERVOSET(7,  angleToPulse(A7));
    I2C_SERVOSET(8,  angleToPulse(A8));
    I2C_SERVOSET(9,  angleToPulse(A9));
    I2C_SERVOSET(10, angleToPulse(A10));
    I2C_SERVOSET(11, angleToPulse(A11));
    I2C_SERVOSET(12, angleToPulse(A12));
    I2C_SERVOSET(13, angleToPulse(A13));
    I2C_SERVOSET(14, angleToPulse(A14));
    I2C_SERVOSET(15, angleToPulse(A15));
    I2C_SERVOSET(16, angleToPulse(A16));
    I2C_SERVOSET(17, angleToPulse(A17));
    I2C_SERVOSET(18, angleToPulse(A18));

    while (!I2C_SERVOEND())
    {
        delay(1);
    }
}

/* ======================================================
   ARDUINO SETUP
   ====================================================== */
void setup()
{
    Serial.begin(UART_BAUD_RATE);
    pinMode(LED, OUTPUT);

    Wire.begin();
    TWSR = 3;
    TWBR = 18;

    delay(500);
}

/* ======================================================
   MAIN LOOP (USER CODE)
   ====================================================== */
void loop()
{
    // -------- Calibration (run once per boot) --------
    for (int i = 1; i <= 18; i++)
    {
        I2C_SERVOMIN(i, 500);
        I2C_SERVOMAX(i, 2500);
        I2C_SERVOOFFSET(i, 1500);
        I2C_SERVOREVERSE(i, 0);
    }

    // -------- All servos to center (90°) --------
    ServoSetAllAngle(
        90,90,90,90,90,90,
        90,90,90,90,90,90,
        90,90,90,90,90,90
    );
    delay(1000);

    // -------- Sweep Servo 1 using ANGLES --------
    for (int a = 0; a <= 180; a += 5)
    {
        I2C_SERVOSET(1, angleToPulse(a));
        delay(30);
    }

    // -------- Stop forever --------
    while (1)
    {
        LEDToggle();
        delay(200);
    }
}

/* ======================================================
   LOW-LEVEL I2C FUNCTIONS (UNCHANGED CORE)
   ====================================================== */

void I2C_SERVOSET(unsigned char servo_num, unsigned int servo_pos)
{
    if (servo_pos < 500) servo_pos = 500;
    else if (servo_pos > 2500) servo_pos = 2500;

    if (servo_pos > 501)
        servo_pos = (((servo_pos - 2) * 2) - 1000);
    else
        servo_pos = 0;

    if (servo_num < 19)
        Wire.beginTransmission(servo1);
    else
        Wire.beginTransmission(servo2);

    Wire.write(servo_num - 1);
    Wire.write(servo_pos >> 8);
    Wire.write(servo_pos & 0xFF);
    Wire.endTransmission();
}

void I2C_SERVOMIN(unsigned char servo_num, unsigned int servo_pos)
{
    servo_pos = constrain(servo_pos, 500, 2500);
    servo_pos = ((servo_pos * 2) - 1000);

    Wire.beginTransmission(servo1);
    Wire.write((servo_num - 1) + (18 * 4));
    Wire.write(servo_pos >> 8);
    Wire.write(servo_pos & 0xFF);
    Wire.endTransmission();
    delay(20);
}

void I2C_SERVOMAX(unsigned char servo_num, unsigned int servo_pos)
{
    servo_pos = constrain(servo_pos, 500, 2500);
    servo_pos = ((servo_pos * 2) - 1000);

    Wire.beginTransmission(servo1);
    Wire.write((servo_num - 1) + (18 * 3));
    Wire.write(servo_pos >> 8);
    Wire.write(servo_pos & 0xFF);
    Wire.endTransmission();
    delay(20);
}

void I2C_SERVOOFFSET(unsigned char servo_num, int value)
{
    value = 3000 - value;
    value -= 1500;
    value = constrain(value, -500, 500);

    if (value > 0) value = 2000 + (value * 2);
    else value = -value * 2;

    Wire.beginTransmission(servo1);
    Wire.write((servo_num - 1) + (18 * 6));
    Wire.write(value >> 8);
    Wire.write(value & 0xFF);
    Wire.endTransmission();
    delay(20);
}

void I2C_SERVOREVERSE(unsigned char servo_num, unsigned char servo_dir)
{
    servo_dir = servo_dir ? 1 : 0;

    Wire.beginTransmission(servo1);
    Wire.write((servo_num - 1) + (18 * 7));
    Wire.write(servo_dir);
    Wire.write(0);
    Wire.endTransmission();
    delay(20);
}

char I2C_SERVOEND(void)
{
    char buffer;
    Wire.beginTransmission(servo1);
    Wire.write(181);
    Wire.endTransmission(false);

    delayMicroseconds(350);
    Wire.requestFrom(servo1, 1, true);
    while (Wire.available())
        buffer = Wire.read();

    return buffer;
}

void LEDToggle(void)
{
    LEDState = !LEDState;
    digitalWrite(LED, LEDState);
}
