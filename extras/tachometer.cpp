#include <Arduino.h>
#include <constants.h>

struct Tachometer
{
#define CYLINDER_COUNT 1                      // Adjust based on your engine configuration
#define ARRAY_SIZE (CYLINDER_COUNT * 35) // 210 size for smoothing
    volatile unsigned long prevTime = 0;
    volatile unsigned long lastInterval = 0;
    volatile unsigned long timeArray[ARRAY_SIZE] = {0};
    volatile int timeCounter = 0;

    void interrupt_code()
    {
        unsigned long currentTime = micros();
        lastInterval = currentTime - prevTime;
        prevTime = currentTime;

        timeCounter = (timeCounter + 1) % ARRAY_SIZE;
        timeArray[timeCounter] = lastInterval;
    }
    float engine_rpm = 0.0f;

    float seconds = 0.0f;
    void calcTach()
    {
        unsigned long avgInterval;
        noInterrupts();
        avgInterval = computeWeightedAverage(timeArray, ARRAY_SIZE);
        interrupts();

        if (avgInterval > 0)
        {
            seconds = avgInterval / 1e6f;

            if (seconds < 0.5f)
            {
                engine_rpm = (60.0f / seconds) / (CYLINDER_COUNT);
            }
            else
            {
                engine_rpm = 0;
            }
        }
    }
};