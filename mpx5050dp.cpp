#include "mpx5050dp.h"

float readPressure(uint16_t pin) {
  
  // int adc = analogRead(pin);
  int adc = random(100,200);
  float voltage = (adc * 5 / 4095.0);

  // Converting the voltage into Pressure kPA
  float kPa = (voltage / 5 - 0.04 ) / 0.018 + 1.25;
  
  kPa = abs(kPa);

  // Converting to PSI unit; 1 kPa = 10.1972 cmH20
  float cmH20 = kPa * 10.1972;
  
  return cmH20;
}