#include "StateJson.h"

namespace {
JsonDocument previousState;
bool previousStateUpdated = false;
}  // namespace
// TODO need to get all toJson and fromJson working for non condensed versions
void fromJson(JsonDocument& doc) {
  Serial.println("=== fromJson INPUT ===");
  serializeJsonPretty(doc, Serial);

  JsonObject train = doc.as<JsonObject>();
  if (train.isNull()) {
    // TODO use fromJson
    app.getCurrentTrain()->fromCondensedJson(train);
  }

  JsonArray tracks = doc["tracks"].as<JsonArray>();

  if (!tracks.isNull()) {
    // Serial.println("convert to map ");

    trackMap.jsonToMap(tracks);
  }

  JsonObject templateTrackDoc = doc["templateTrack"].as<JsonObject>();

  if (!templateTrackDoc.isNull()) {
    bool success = false;

    Track temporaryTrack(success, templateTrackDoc, false);
    if (success) {
      temporaryTrack.setInclude(false);
      app.setTemplateTrack(temporaryTrack);
      // Serial.println("set template Track");
    } else {
      Serial.println("didn't set template Track");
    }
  }
}

void toJson(JsonDocument& doc) {
  JsonObject train = doc.to<JsonObject>();
  // TODO us toJson?
  app.getCurrentTrain()->toCondensedJson(train);

  JsonDocument mapDoc;
  trackMap.mapToJson(mapDoc);

  // mapToJson() already creates the "tracks" property.
  doc["tracks"] = mapDoc["tracks"];

  JsonObject templateTrackDoc = doc["templateTrack"].to<JsonObject>();

  if (const Track* track = app.getTemplateTrack()) {
    track->toJson(templateTrackDoc);
  }
}

void fromCondensedJson(JsonDocument& doc) {
  Serial.println("=== fromCondensedJson INPUT ===");
  serializeJson(doc, Serial);

  JsonObject train = doc.as<JsonObject>();
  if (!train.isNull()) {
    app.getCurrentTrain()->fromCondensedJson(train);
  }
  JsonArray tracks = doc["tracks"].as<JsonArray>();

  if (!tracks.isNull()) {
    // Serial.println("convert to map ");

    trackMap.condensedJsonToMap(tracks);
  }

  JsonObject templateTrackDoc = doc["templateTrack"].as<JsonObject>();

  if (!templateTrackDoc.isNull()) {
    bool success = false;

    Track temporaryTrack(success, templateTrackDoc, true);
    if (success) {
      temporaryTrack.setInclude(false);
      app.setTemplateTrack(temporaryTrack);
      // Serial.println("set template Track");
    } else {
      Serial.println("didn't set template Track");
    }
  }
}

void toCondensedJson(JsonDocument& doc) {
  JsonObject train = doc.to<JsonObject>();
  app.getCurrentTrain()->toCondensedJson(train);

  JsonDocument mapDoc;
  trackMap.mapToCondensedJson(mapDoc);

  // mapToJson() already creates the "tracks" property.
  doc["tracks"] = mapDoc["tracks"];

  JsonObject templateTrackDoc = doc["templateTrack"].to<JsonObject>();

  if (const Track* track = app.getTemplateTrack()) {
    track->toCondensedJson(templateTrackDoc);
  }
}

bool hasStateChanged() {
  JsonDocument state;

  toCondensedJson(state);
  if (state.isNull()) {
    return false;
  }

  if (!previousStateUpdated) {
    previousState = state;  // Ensure previousState is a JsonDocument type
    previousStateUpdated = true;
    return false;  // Return  because nothing was sent yet
  }

  if (previousState == state) {
    return false;
  }
  // Serial.println("refreshAndSend");

  previousState = state;
  return true;
}