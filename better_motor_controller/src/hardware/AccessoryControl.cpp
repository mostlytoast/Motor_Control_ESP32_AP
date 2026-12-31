#include "AccessoryControl.h"

void accessoryControl_begin() {
  pinMode(ACCESSORY1_PIN, OUTPUT);
  pinMode(ACCESSORY2_PIN, OUTPUT);
  // pinMode(ACCESSORY3_PIN, OUTPUT);
  // pinMode(ACCESSORY4_PIN, OUTPUT);

  updateAccessoryPins();
}

void updateAccessoryPins() {
  digitalWrite(ACCESSORY1_PIN,
               app.getCurrentTrain()->getAccessory1State() ? HIGH : LOW);
  digitalWrite(ACCESSORY2_PIN,
               app.getCurrentTrain()->getAccessory2State() ? HIGH : LOW);
  // digitalWrite(ACCESSORY3_PIN,
  //              app.getCurrentTrain()->getAccessory3State() ? HIGH : LOW);
  // digitalWrite(ACCESSORY4_PIN,
  //              app.getCurrentTrain()->getAccessory4State() ? HIGH : LOW);
}

// TODO create a secondary system for the whistle even tho they both act like
// leds, plan on using different port for whistle? also have it ramp up and down