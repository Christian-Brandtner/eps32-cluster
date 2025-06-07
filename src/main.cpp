#include <Arduino.h>

const int pulsePin = 4; // GPIO pin connected to voltage sensing board output
volatile unsigned long lastMicros = 0;
volatile unsigned long intervalMicros = 0;
volatile bool newPulse = false;
volatile bool hasStarted = false;

void IRAM_ATTR onPulse()
{

  if (!hasStarted)
  {
    hasStarted = true;
  }
  if (hasStarted)
  {
    unsigned long now = micros();
    intervalMicros = now - lastMicros;
    if (intervalMicros > 1e6)
    {
      newPulse = true;
      lastMicros = now;
    }
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(pulsePin, INPUT);
  attachInterrupt(digitalPinToInterrupt(pulsePin), onPulse, FALLING); // RISING or FALLING based on signal
  Serial.println("EEC-IV Pulse Logger Ready");
}

void loop()
{
  static unsigned long lastCheck = 0;

  // Handle incoming pulses
  if (newPulse)
  {
    noInterrupts();
    unsigned long microsCopy = intervalMicros;
    newPulse = false;
    interrupts();

    float seconds = microsCopy / 1e6;

    if (seconds <= 5 && seconds >= 1)
    {
      Serial.print(seconds, 3); // Show milliseconds precision
      Serial.println("s");
    }

    lastCheck = millis();
  }

  // Handle timeout >5s
  if (hasStarted && (millis() - lastCheck > 5000))
  {
    Serial.println("5s");
    lastCheck = millis(); // reset to avoid repeated 5s ticks
  }
}
