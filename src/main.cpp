#include <Arduino.h>
#include <TM1637Display.h>

#define MAGNET_COUNT_0 10
#define CYLINDER_COUNT 6
#define TIRE_DIAMETER 26.5f
#define TIRE_CIRCUMFERENCE (TIRE_DIAMETER * 3.141593f)
#define GEAR_RATIO 3.73f
#define SPEED_ARRAY_SIZE (MAGNET_COUNT_0 * 10)
#define TACH_ARRAY_SIZE (CYLINDER_COUNT * 35) //210 size for smoothing
#define TO_MPH (TIRE_CIRCUMFERENCE / (GEAR_RATIO * 1056.0f))
#define PULSES_PER_REV (CYLINDER_COUNT / 2)
#define RPM_DIVIDER (60 / PULSES_PER_REV)

#define CLK_ONE 5
#define DIO_ONE 4
#define CLK_TWO 25
#define DIO_TWO 26

TM1637Display displayOne(CLK_ONE, DIO_ONE);
TM1637Display displayTwo(CLK_TWO, DIO_TWO);

volatile unsigned long prevTachTime = 0;
volatile unsigned long prevSpeedTime = 0;
volatile unsigned long lastSpeedInterval = 0;
volatile unsigned long lastTachInterval = 0;
volatile unsigned long speedTimeArray[SPEED_ARRAY_SIZE] = {0};
volatile unsigned long tachTimeArray[TACH_ARRAY_SIZE] = {0};
volatile int timeCounterTach = 0;
volatile int timeCounterSpeed = 0;


int brightness = 4;
float shaftRPM = 0.0f;
float speed_mph = 0.0f;
float engine_rpm = 0.0f;
float speedSeconds = 0.0f;
float tachSeconds = 0.0f;

unsigned long computeWeightedAverage(const volatile unsigned long *arr, int size)
{
  float sum = 0.0;
  float weightSum = 0.0;

  for (int i = 0; i < size; ++i)
  {
    float weight = (i >= (0.8 * size)) ? 2.0 : 1.0;
    sum += arr[i] * weight;
    weightSum += weight;
  }

  return (weightSum > 0) ? (sum / weightSum) : 0;
}

void IRAM_ATTR hall_detect_0()
{
  unsigned long currentTime = micros();
  lastSpeedInterval = currentTime - prevSpeedTime;
  prevSpeedTime = currentTime;

  timeCounterSpeed = (timeCounterSpeed + 1) % SPEED_ARRAY_SIZE;
  speedTimeArray[timeCounterSpeed] = lastSpeedInterval;
}

void IRAM_ATTR tach_detect()
{
  unsigned long currentTime = micros();
  lastTachInterval = currentTime - prevTachTime;
  prevTachTime = currentTime;

  timeCounterTach = (timeCounterTach + 1) % TACH_ARRAY_SIZE;
  tachTimeArray[timeCounterTach] = lastTachInterval;
}

void setup()
{
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), hall_detect_0, RISING);
  prevSpeedTime = micros();
  prevTachTime = micros();

  pinMode(33, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(33), tach_detect, RISING);

  // pinMode(26, INPUT_PULLUP);

  displayOne.setBrightness(brightness);
  displayTwo.setBrightness(brightness);
  displayOne.clear();
  displayTwo.clear();
}
void calcSpeed()
{
  unsigned long avgSpeedInterval;
  noInterrupts();
  avgSpeedInterval = computeWeightedAverage(speedTimeArray, SPEED_ARRAY_SIZE);
  interrupts();

  if (avgSpeedInterval > 0)
  {
    speedSeconds = avgSpeedInterval / 1e6f;
    shaftRPM = (60.0f / speedSeconds) / MAGNET_COUNT_0;

    if (speedSeconds < 0.5f)
    {
      speed_mph = shaftRPM * TO_MPH;
    }
    else
    {
      speed_mph = 0;
    }
  }
}
void calcTach()
{
  unsigned long avgTachInterval;
  noInterrupts();
  avgTachInterval = computeWeightedAverage(tachTimeArray, TACH_ARRAY_SIZE);
  interrupts();

  if (avgTachInterval > 0)
  {
    tachSeconds = avgTachInterval / 1e6f;

    if (tachSeconds < 0.5f)
    {
      engine_rpm = (RPM_DIVIDER / tachSeconds);
    }
    else
    {
      engine_rpm = 0;
    }
  }
}
void display()
{
  int displayOneVal = (int)(speed_mph * 100); // e.g., 0.10 -> 10 -> shows as 00:10
  int displayTwoVal = (int)(engine_rpm);

  displayOne.showNumberDecEx(displayOneVal, 0b01000000, false);
  displayTwo.showNumberDec(displayTwoVal, false);
}
void update(int refreshRate)
{
  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 1000 / refreshRate)
  {
    lastUpdate = millis();
    calcSpeed();
    calcTach();
    display();
  }
}
void loop()
{
  update(8);
}

/************ PLANS HERE ***********/
/*
create PCB with:
- ESP32 headers
- DRV8834 stepper drivers
- MCP23017 port expander for additional GPIOs
- Connectors for:
  - TM1637 displays
    - Clock and Data lines
  - Hall effect sensor
    - VCC, GND, Signal
  - Tachometer input
    - Voltage divider to PIP
  - Fuel level sensor
    - Voltage divider
  - ECT sensor
    - Voltage divider
  - Oil pressure sensor
    - Voltage divider
  - Battery voltage sensor
    - Voltage divider
  - Stepper motors
  - Power (5V and GND)
  - Listening pin for EEC-IV diagnostics
- Include necessary decoupling capacitors and pull-up resistors
*/