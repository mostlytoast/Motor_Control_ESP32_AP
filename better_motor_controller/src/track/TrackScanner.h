
#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

#include "../../../shared/track/PathFinder.h"
#include "../../../shared/track/map.h"
#include "../../../shared/utils/AppState.hpp"
#include "../../../shared/utils/Uid.hpp"
#include "../Config.h"
#include "../hardware/NFC.h"

class TrackScanner {
 public:
  TrackScanner(TrackMap& map);

  // Start scanning tracks.
  void begin();

  // Give a newly scanned NFC UID to the scanner.
  void processScans();

  // Process commands such as 'D'.
  void processSerial();

 private:
  bool nfcEnabled = false;
  TrackMap& trackMap;
  NFC nfc;

  // First tag of the current track.
  Uid firstTagUid;

  bool haveFirstTag;

  Uid previousScannedUid;

  bool havePreviousTag;

  Uid connectionTagUid;

  bool haveConnectionTag;

  TrackPathFinder pathFinder;
  Uid backwardsUid;
  Uid forwardsUid;
  void pathFind();
  bool isDuplicate(const Uid& uid, Uid& previousScannedUid);
  // Write the track associated with a tag.
  //   todo rename
  bool writeTrackForTag(const Uid& uid, JsonObject& jsonTag);
  // void addObject(const Uid& uid, JsonObject& jsonTag);

  void addTrackToMap(const Uid& uid, JsonObject& jsonTag);
  // Track creation.
  void registerScannedTracks(const Uid& uid);
  void createTrackFromTemplate(const Uid& uid);
  void trackLocation(const Uid& uid);

  void writeTag(const Uid& uid, JsonObject& jsonTag);
  // Track lookup.
  Track* findTrackByUid(Uid uid);

  // JSON.

  // UID helpers.

  // void copyUid(uint8_t* destination, const uint8_t* source);
};
extern TrackMap trackMap;
extern TrackScanner trackScanner;