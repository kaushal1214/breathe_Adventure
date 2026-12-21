#ifndef SENSOR_MPX5050H
#define SENSOR_MPX5050H

#include <stdint.h>
#include <stdlib.h>
#include <Arduino.h>

#define Voffset 0.08436
#define SENSOR_PIN 34

// Pin connections:  
//     [ Sensor ]          [ ESP32 ]
//     Pin 1       =====>   Pin 34
//     Pin 2       =====>   GND
//     Pin 3       =====>   5V
//     Pin 4       NC
//     Pin 5       NC
//     Pin 6       NC


// The function to read from Pin and convert it in kPa
float readPressure(uint16_t pin);

#endif