#include <Arduino.h>
#include <ArduinoJson.h>
#include <Preferences.h>

extern Preferences preferences;

class SavePrefs {
 public:
  bool save(JsonDocument prefs, String key) {
    String prefsString;
    serializeJson(prefs, prefsString);
    preferences.begin("data", false);  // false = read/write mode
    preferences.putString(key.c_str(), prefsString);
    size_t remaining = preferences.freeEntries();
    Serial.printf("Free NVS entries: %u (~%u bytes)\n", remaining,
                  remaining * 32);
    preferences.end();

    return true;
  }
  bool load(JsonDocument& prefs, String key) {

    preferences.begin("data", true);  // true = read-only mode
    String jsonString = preferences.isKey(key.c_str()) ? preferences.getString(key.c_str()) : "{}";
    // String jsonString =
    //     preferences.getString(key.c_str(), "{}");  // Default to empty JSON
    preferences.end();

    // 2. Deserialize the String back into a JSON document
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, jsonString);

    if (error) {
      Serial.print("JSON parse failed: ");
      Serial.println(error.c_str());
      return false;
    }
    prefs = doc;

    return true;
  }
  void clear() {
    preferences.begin("my-app", false);  // must be read-write
    preferences.clear();
    preferences.end();
  }
};