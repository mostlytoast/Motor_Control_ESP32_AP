#include "better_motor_controller.h"

// TODO convert everything into classes at least what makes sense
// ==============================================
// GLOBAL VARIABLE DEFINITIONS
// ==============================================
char serialBuffer[APP_SERIAL_BUFFER_SIZE];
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

  accessoryControl_begin();

  setupWifi();

  if (!espnowController.setupESPNow(
          toCondensedJson, fromCondensedJson, []() { app.reset(); },
          []() -> const String& { return app.getCurrentTrain()->getName(); })) {
    app.getCurrentTrain()->setStatusLabelText("ERROR");
  }

  WebServer_begin();

  trackScanner.begin();

  Uid emptyUid;

  audio.setupAudio();

  Serial.println("ESP-NOW multi-controller receiver ready");
  // load in prefs
  // JsonDocument doc;

  // if (savePrefs.load(doc)) {
  //   fromCondensedJson(doc);
  //   Serial.println("loaded prefs");
  // }

  app.reset();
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

  JsonDocument docOptions;
  JsonDocument docTracks;

  if (savePrefs.load(docOptions, "opt") && savePrefs.load(docTracks, "trk") &&
      !app.getCurrentTrain()->getHasLoadedPrefsState()) {
    JsonDocument doc;
    doc["o"] = docOptions;
    doc["tracks"] = docTracks;

    // load after connection is established
    //  doc["s"] = nullptr;
    fromCondensedJson(doc);
    Serial.println("loaded prefs");
    app.getCurrentTrain()->setHasLoadedPrefsState(true);
  } else if (app.getCurrentTrain()->getUpdateOptionsState()) {
    JsonDocument doc;
    toCondensedJson(doc);
    // doc["s"] = nullptr;
    savePrefs.save(doc["o"], "opt");
    savePrefs.save(doc["tracks"], "trk");

    Serial.println("saved prefs");
    app.getCurrentTrain()->setUpdateOptionsState(false);
    // save pref? make sure that track is not overwritten somehow?
    // need to save prefs for things like name audio settings and tracks
  }

  if (app.getCurrentTrain()->getClearOptionsState()) {
    // JsonDocument doc;

    // savePrefs.save(doc, "opt");
    // savePrefs.save(doc, "trk");
    savePrefs.clear();
    Serial.println("cleared prefs");
    app.getCurrentTrain()->setClearOptionsState(false);
  }

  if (hasStateChanged()) {
    JsonDocument doc;
    toCondensedJson(doc);
    // doc["s"] = nullptr;
    savePrefs.save(doc["tracks"], "trk");

    Serial.println("saved prefs for track");
    app.getCurrentTrain()->setUpdateOptionsState(false);
  }
  // Motor ramp

  updateMotorRamp();

  updateAccessoryPins();

  delay(5);
}
