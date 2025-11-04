#include <stdint.h>
// use 12 bit precision for LEDC timer
#define LEDC_TIMER_12_BIT 12

// use 5000 Hz as a LEDC base frequency
#define LEDC_BASE_FREQ 5000

void ledcAnalogWrite(uint8_t pin, uint32_t value, uint32_t valueMax = 255) {
  // calculate duty, 4095 from 2 ^ 12 - 1
  uint32_t duty = (4095 / valueMax) * min(value, valueMax);

  // write duty to LEDC
  ledcWrite(pin, duty);
}


void contrast_setup() {
  // Setup timer and attach timer to a led pin
  ledcAttach(USR_CONTRAST_PIN, LEDC_BASE_FREQ, LEDC_TIMER_12_BIT);
}


void contrast_set(uint8_t value){
uint32_t rvalue = (value > 15) ? ( value % 15 ) * 17 : value * 17;

ledcAnalogWrite(USR_CONTRAST_PIN,rvalue, 255);
}