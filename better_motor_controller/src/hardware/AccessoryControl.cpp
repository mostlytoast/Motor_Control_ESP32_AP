#include "AccessoryControl.h"

void AccessoryControl_begin() {
  pinMode(ACCESSORY1_PIN, OUTPUT);
  pinMode(ACCESSORY2_PIN, OUTPUT);
  pinMode(ACCESSORY3_PIN, OUTPUT);
  pinMode(ACCESSORY4_PIN, OUTPUT);

  updateLeds();
}

void updateLeds() {
  digitalWrite(ACCESSORY1_PIN, app.getAccessory1State() ? HIGH : LOW);
  digitalWrite(ACCESSORY2_PIN, app.getAccessory2State() ? HIGH : LOW);
  digitalWrite(ACCESSORY3_PIN, app.getAccessory3State() ? HIGH : LOW);
  digitalWrite(ACCESSORY4_PIN, app.getAccessory4State() ? HIGH : LOW);
}

// TODO create a secondary system for the whistle even tho they both act like
// leds, plan on using different port for whistle? also have it ramp up and down