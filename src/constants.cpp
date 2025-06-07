#include "constants.h"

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
