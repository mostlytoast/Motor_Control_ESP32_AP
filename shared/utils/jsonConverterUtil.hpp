#ifndef JSON_CONVERTER_UTIL
#define JSON_CONVERTER_UTIL
#include <ArduinoJson.h>

#include <iostream>
#include <string>

template <typename T>
struct ConversionData {
  T* value;
  String key = "";
  void (*)(JsonDocument&) toCondensedJson() = nullptr;
  void (*)(JsonDocument&) fromCondensedJson() = nullptr;
};

class JsonConverterUtil {
 public:
  template <typename T>
  void addToConfig(ConversionData<T> conversionData, JsonDocument& doc);

 private:
};
#endif  // JSON_CONVERTER_UTIL