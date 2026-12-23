#include "better_motor_controller.h"

// TODO convert everything into classes at least what makes sense
// ==============================================
// GLOBAL VARIABLE DEFINITIONS
// ==============================================
char serialBuffer[SERIAL_BUFFER_SIZE];
size_t serialBufferLength = 0;
AudioManager audio;
TrackMap trackMap;
TrackScanner trackScanner(trackMap);
SavePrefs savePrefs;

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);

  Serial.println("Main setup");

  setupMotor();

  setMotor(0);

  LedControl_begin();

  setupWifi();

  if (!espnowController.setupESPNow(getCondensedJsonFromState,
                                    getStateFromCondensedJson,
                                    []() { app.reset(); }, app.getName())) {
    app.setStatusLabelText("ERROR");
  }

  WebServer_begin();

  trackScanner.begin();

  Uid emptyUid;

  audio.setupAudio();

  Serial.println("ESP-NOW multi-controller receiver ready");
  // load in prefs
  JsonDocument doc;

  if (savePrefs.load(doc)) {
    doc["state"] = nullptr;
    getStateFromCondensedJson(doc);
    Serial.println("loaded prefs");
  }
}

// =====================================================
// LOOP
// =====================================================

void loop() {
  // Process ESP-NOW commands
  // Serial.print("Free Heap: ");
  // Serial.print(ESP.getFreeHeap());
  // Serial.println(" bytes");

  // // Print largest contiguous block (useful for detecting fragmentation)
  // Serial.print("Largest Free Block: ");
  // Serial.print(ESP.getMaxAllocHeap());
  // Serial.println(" bytes");
  espnowController.espnowUpdate();
  audio.updateAudioState();

  // Automatic mode

  // track scanner
  // TODO find faster way to read maybe do shorter tag data? likely want to do
  // so you dont have to modify library to exced 64 page read limit

  trackScanner.processScans();

  trackScanner.processSerial();

  if (hasStateChanged()) {
    JsonDocument doc;
    getCondensedJsonFromState(doc);
    doc["state"] = nullptr;
    savePrefs.save(doc);
    Serial.println("saved prefs");

    // save pref? make sure that track is not overwritten somehow?
    // need to save prefs for things like name audio settings and tracks
  }
  // Motor ramp

  updateMotorRamp();

  updateLeds();

  delay(5);
}
