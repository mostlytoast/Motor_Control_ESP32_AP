#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <AsyncTCP.h>

#include "Config.h"
// #include "../../shared/communication/ControllerStorage.h"
#include "../../shared/communication/EspnowController.h"
#include "../../shared/track/map.h"
#include "../../shared/utils/AppState.hpp"
#include "../../shared/utils/StateJson.h"
#include "hardware/AccessoryControl.h"
#include "hardware/MotorControl.h"
#include "managers/AudioManager.h"
#include "managers/WifiManager.h"
#include "track/TrackScanner.h"
#include "utils/SavePrefs.hpp"
#include "website/WebServer.h"
// todo include link sources of audio files?
extern char serialBuffer[APP_SERIAL_BUFFER_SIZE];

extern size_t serialBufferLength;
