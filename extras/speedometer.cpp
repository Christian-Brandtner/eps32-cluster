#include <Arduino.h>
#include <constants.h>
struct Speedometer
{
#define MAGNET_COUNT_0 10
#define CYLINDER_COUNT 1
#define TIRE_DIAMETER 26.5f
#define TIRE_CIRCUMFERENCE (TIRE_DIAMETER * 3.141593f)
#define GEAR_RATIO 3.73f
#define TO_MPH (TIRE_CIRCUMFERENCE / (GEAR_RATIO * 1056.0f))
#define ARRAY_SIZE (MAGNET_COUNT_0 * 10)

    volatile unsigned long prevTime = 0;
    volatile unsigned long lastInterval = 0;
    volatile int timeCounter = 0;
    volatile unsigned long timeArray[ARRAY_SIZE] = {0};
    void interrupt_code()
    {
        unsigned long currentTime = micros();
        lastInterval = currentTime - prevTime;
        prevTime = currentTime;

        timeCounter = (timeCounter + 1) % ARRAY_SIZE;
        timeArray[timeCounter] = lastInterval;
    }
    float shaftRPM = 0.0f;
    float mph = 0.0f;
    float seconds = 0.0f;
    void calcSpeed()
    {
        unsigned long avgInterval;
        noInterrupts();
        avgInterval = computeWeightedAverage(timeArray, ARRAY_SIZE);
        interrupts();

        if (avgInterval > 0)
        {
            seconds = avgInterval / 1e6f;
            shaftRPM = (60.0f / seconds) / MAGNET_COUNT_0;

            if (seconds < 0.5f)
            {
                mph = shaftRPM * TO_MPH;
            }
            else
            {
                mph = 0;
            }
        }
    }
};