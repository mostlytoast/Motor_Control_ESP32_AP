#ifndef APP_STATE_HPP
#define APP_STATE_HPP

#include <Arduino.h>

#include <vector>

#include "../track/Point.hpp"
#include "../track/Tag.hpp"
#include "../track/Tracks.hpp"
#include "../track/Trains.hpp"
#include "Uids.hpp"
#include <functional>
#include <string>
// AppState app;

class AppState {
 public:
  // -------------------------
  // Constructor
  // -------------------------

  AppState() {
    // scannerMode = NORMAL;
    // previousScanMode = scannerMode;
    currentTrain = {};
    currentTracks = {};

    initDefaults();
  }

  void reset() { initDefaults(); }

  // -------------------------
  // ACCESSORYs
  // -------------------------

  std::function<void()> toggleAccessory1StateLambda = [this]() {
    currentTrain.setAccessory1State(!currentTrain.getAccessory1State());
  };

  std::function<bool()> getAccessory1StateLambda = [this] {
    return currentTrain.getAccessory1State();
  };

  std::function<void()> toggleAccessory2StateLambda = [this]() {
    currentTrain.setAccessory2State(!currentTrain.getAccessory2State());
  };
  std::function<bool()> getAccessory2StateLambda = [this] {
    return currentTrain.getAccessory2State();
    ;
  };

  std::function<void()> toggleAccessory3StateLambda = [this]() {
    currentTrain.setAccessory3State(!currentTrain.getAccessory3State());
  };

  std::function<bool()> getAccessory3StateLambda = [this] {
    return currentTrain.getAccessory3State();
  };

  std::function<void()> toggleAccessory4StateLambda = [this]() {
    currentTrain.setAccessory4State(!currentTrain.getAccessory3State());
  };

  std::function<bool()> getAccessory4StateLambda = [this] {
    return currentTrain.getAccessory4State();
  };

  // -------------------------
  // Automatic mode
  // -------------------------

  std::function<void()> toggleAutoStateLambda = [this]() {
    currentTrain.setAutoState(!currentTrain.getAutoState());
  };

  std::function<bool()> getAutoStateLambda = [this] {
    return currentTrain.getAutoState();
    ;
  };

  std::function<bool()> getScannerModeNormalLambda = [this] {
    return currentTrain.getScannerMode() == NORMAL;
  };
  std::function<bool()> getScannerModeRegisterTracksLambda = [this] {
    return currentTrain.getScannerMode() == REGISTER_TRACKS;
  };
  std::function<bool()> getScannerModeWritingTracksLambda = [this] {
    return currentTrain.getScannerMode() == WRITING_TRACKS;
  };
  std::function<bool()> getScannerModeScanningTracksLambda = [this] {
    return currentTrain.getScannerMode() == SCANNING_TRACKS;
  };
  std::function<bool()> getScannerModePathFindingLambda = [this] {
    return currentTrain.getScannerMode() == PATH_FINDING;
  };

  std::function<void()> setScannerModeNormalLambda = [this]() {
    currentTrain.setScannerMode(NORMAL);
  };
  std::function<void()> setScannerModeRegisterTracksLambda = [this]() {
    currentTrain.setScannerMode(REGISTER_TRACKS);
  };
  std::function<void()> setScannerModeWritingTracksLambda = [this]() {
    currentTrain.setScannerMode(WRITING_TRACKS);
  };
  std::function<void()> setScannerModeScanningTracksLambda = [this]() {
    currentTrain.setScannerMode(SCANNING_TRACKS);
  };
  std::function<void()> setScannerModePathFindingLambda = [this]() {
    currentTrain.setScannerMode(PATH_FINDING);
  };

  std::function<const char*()> getScannerStatusLabelLambda = [this] {
    // if (!getScannerStatusLabelText().equals("")) {
    static char text[32];

    std::snprintf(text, sizeof(text), "%s",
                  currentTrain.getScannerStatusLabelText().c_str());

    return text;
    // }
  };

  std::function<const char*()> getPathFinderStatusLambda = [this] {
    if (!currentTrain.getPathFinderStatusText().equals("")) {
      static char text[32];

      std::snprintf(text, sizeof(text), "%s",
                    currentTrain.getPathFinderStatusText().c_str());

      return text;
    } else {
      static char text[32];

      std::snprintf(text, sizeof(text), "none");

      return text;
    }
  };

  std::function<void()> toggleAmbianceAudioStateLambda = [this]() {
    currentTrain.setAmbianceAudioState(!currentTrain.getAmbianceAudioState());
  };

  std::function<bool()> getAmbianceAudioStateLambda = [this] {
    return currentTrain.getAmbianceAudioState();
    ;
  };

  std::function<void()> increaseUserSpeedLambda = [this]() {
    currentTrain.setUserSpeed(
        clampInt(currentTrain.getUserSpeed() + 10, -MAX_PWM, MAX_PWM));
  };

  std::function<void()> setUserSpeedZeroLambda = [this]() {
    currentTrain.setUserSpeed(0);
  };
  std::function<void()> decreaseUserSpeedLambda = [this]() {
    currentTrain.setUserSpeed(
        clampInt(currentTrain.getUserSpeed() - 10, -MAX_PWM, MAX_PWM));
  };
  std::function<float()> getUserSpeedLambda = [this] {
    return static_cast<float>(currentTrain.getUserSpeed());
  };
  std::function<const char*()> getUserSpeedLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Speed: %d",
                  abs(currentTrain.getUserSpeed()));
    return text;
  };

  std::function<void()> increaseRampTimeLambda = [this]() {
    currentTrain.setRampTime(
        clampInt(currentTrain.getRampTime() + kRampStep, kRampMin, kRampMax));
  };

  std::function<void()> decreaseRampTimeLambda = [this]() {
    currentTrain.setRampTime(
        clampInt(currentTrain.getRampTime() - kRampStep, kRampMin, kRampMax));
  };
  // -------------------------
  // Ramp
  // -------------------------

  std::function<const char*()> getRampTimeLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Ramp: %lu",
                  currentTrain.getRampTime() / 1000);
    return text;
  };

  // train
  Train* getCurrentTrain() { return &currentTrain; }

  // template track
  void setTemplateTrack(const Track& track) {
    // Serial.println("set template");
    templateTrack_ = track;
  }

  Track* getTemplateTrack() { return &templateTrack_; }

  const Track* getTemplateTrack() const { return &templateTrack_; }

  TrackType getSelectedTrackType() { return selectedTrackType; }
  void setSelectedTrackType(TrackType selectedTrackType_) {
    previousSelectedTrackType = selectedTrackType;
    selectedTrackType = selectedTrackType_;
  }
  TrackType getPreviousSelectedTrackType() { return previousSelectedTrackType; }

  Tracks* getCurrentTracks() { return &currentTracks; }
  std::function<const char*()> getTrackCountLabelLambda = [this] {
    static char text[32];
    snprintf(text, sizeof(text), "Tracks: %u",
             static_cast<unsigned>(getCurrentTracks()->size()));
    return text;
  };

  std::function<void()> clearTracksLambda = [this]() {
    currentTracks.clear();
    currentTracks = {};
    tracks.clear();
  };

  std::function<const char*()> getStatusLabelLambda = [this] {
    // if (!getStatusLabelText().equals("")) {
    static char text[32];

    std::snprintf(text, sizeof(text), "%s",
                  currentTrain.getStatusLabelText().c_str());

    return text;
    // }
  };

  std::function<void(float)> setMinPwmLambda = [this](float value) {
    currentTrain.setMinPwm(static_cast<int>(value));
  };

  std::function<float()> getMinPwmLambda = [this] {
    return static_cast<float>(currentTrain.getMinPwm());
  };

  std::function<const char*()> getMinPwmLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Min PWM: %d",
                  abs(currentTrain.getMinPwm()));
    return text;
  };
  float getValueOffset() { return valueOffset; }
  std::function<void(float)> setLowAudioOffsetLambda = [this](float value) {
    currentTrain.setLowAudioOffset(value / valueOffset);
  };

  std::function<float()> getLowAudioOffsetLambda = [this] {
    return static_cast<float>(currentTrain.getLowAudioOffset()) * valueOffset;
  };

  std::function<const char*()> getLowAudioOffsetLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Low Offset: %.2f",
                  abs(currentTrain.getLowAudioOffset()));
    return text;
  };

  std::function<void(float)> setHighAudioOffsetLambda = [this](float value) {
    currentTrain.setHighAudioOffset(value / valueOffset);
  };

  std::function<float()> getHighAudioOffsetLambda = [this] {
    return static_cast<float>(currentTrain.getHighAudioOffset() * valueOffset);
  };

  std::function<const char*()> getHighAudioOffsetLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "High Offset: %.2f",
                  abs(currentTrain.getHighAudioOffset()));
    return text;
  };

  std::function<void(float)> setAmbianceSoundVolumeLambda =
      [this](float value) {
        currentTrain.setAmbianceSoundVolume(value / valueOffset);
      };

  std::function<float()> getAmbianceSoundVolumeLambda = [this] {
    return static_cast<float>(currentTrain.getAmbianceSoundVolume() *
                              valueOffset);
  };

  std::function<const char*()> getAmbianceSoundVolumeLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Ambiance Vol: %.2f",
                  abs(currentTrain.getAmbianceSoundVolume()));
    return text;
  };

  std::function<void(float)> setMovementSoundVolumeLambda =
      [this](float value) {
        currentTrain.setMovementSoundVolume(value / valueOffset);
      };

  std::function<float()> getMovementSoundVolumeLambda = [this] {
    return static_cast<float>(currentTrain.getMovementSoundVolume() *
                              valueOffset);
  };

  std::function<const char*()> getMovementSoundVolumeLabelLambda = [this] {
    static char text[32];
    std::snprintf(text, sizeof(text), "Movement Vol: %.2f",
                  abs(currentTrain.getMovementSoundVolume()));
    return text;
  };
  // name

  std::function<std::string(const char*)> updateNameLambda =
      [this](const char* text) {
        currentTrain.setName(text);

        if (!currentTrain.getName().equals("")) {
          static char text[32];

          std::snprintf(text, sizeof(text), "%s",
                        currentTrain.getName().c_str());

          return text;
        } else {
          static char text[32];

          std::snprintf(text, sizeof(text), "No name");

          return text;
        }
        // return std::string(currentTrain.getName().c_str());
      };

  // update option

  std::function<void()> updateOptionStateLambda = [this]() {
    currentTrain.setUpdateOptionsState(true);
  };

  std::function<void()> clearOptionStateLambda = [this]() {
    currentTrain.setClearOptionsState(true);
  };

  // std::function<const char*(const char*)> updateNameLambda =
  //     [this](const char* text) {
  //       currentTrain.setName(text);
  //       return currentTrain.getName().c_str();
  //     };

 private:
  void initDefaults() {
    // Serial.println("reset app");

    // template track
    Track templateTrack_;
    hasTemplateTrack_ = false;

    selectedTrackType = CURVED;
    previousSelectedTrackType = CURVED;

    currentTracks.clear();
    currentTracks = {};

    currentTrain.initDefaults();
  }

  // template track
  Track templateTrack_;
  bool hasTemplateTrack_;

  TrackType selectedTrackType;
  TrackType previousSelectedTrackType;

  Tracks currentTracks;

  Train currentTrain;

  const float valueOffset = 100.0;

};
extern AppState app;

#endif  // APP_STATE_HPP
