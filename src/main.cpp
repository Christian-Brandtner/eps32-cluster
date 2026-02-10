#include <Arduino.h>
#include <constants.h>
#include <TM1637Display.h>
#include <tachometer.cpp>
#include <speedometer.cpp>

#define CLK_ONE 5
#define DIO_ONE 4
#define CLK_TWO 25
#define DIO_TWO 26

const int refresh = 9;

TM1637Display displayOne(CLK_ONE, DIO_ONE);
TM1637Display displayTwo(CLK_TWO, DIO_TWO);

Tachometer tach;
Speedometer speed;

volatile int timeCounter = 0;
int brightness = 4;

void IRAM_ATTR speed_detect()
{
  speed.interrupt_code();
}
void IRAM_ATTR tach_detect()
{
  tach.interrupt_code();
}

void setup()
{
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), speed_detect, RISING);
  speed.prevTime = micros();
  tach.prevTime = micros();

  pinMode(33, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(33), tach_detect, RISING);

  // pinMode(26, INPUT_PULLUP);

  displayOne.setBrightness(brightness);
  displayTwo.setBrightness(brightness);
  displayOne.clear();
  displayTwo.clear();
}

void display()
{
  int displayOneVal = (int)(speed.mph * 100); // e.g., 0.10 -> 10 -> shows as 00:10
  int displayTwoVal = (int)(tach.engine_rpm);

  displayOne.showNumberDecEx(displayOneVal, 0b01000000, false);
  displayTwo.showNumberDec(displayTwoVal, false);
}
void update(int refreshRate)
{
  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 1000 / refreshRate)
  {
    lastUpdate = millis();
    speed.calcSpeed();
    tach.calcTach();
    display();
  }
}
void loop()
{
  update(8);
}

/************ PLANS HERE ***********/
/*
button to control brightness, wire into dimmer switch, check voltage every 2s, 3.3V = 7 | 1V = 0 | Each 3.2V is one step
ok button easier
maybe test getting input from o2 sensor
also attempt fuel level sensing
 */