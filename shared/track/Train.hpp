#ifndef TRAIN_HPP
#define TRAIN_HPP
#include <ArduinoJson.h>
#include <string.h>

#include <iostream>

#include "../utils/Math.hpp"
#include "../utils/Uid.hpp"
#include "Arduino.h"
#include "Point.hpp"
#include "Tags.hpp"

enum ScannerMode {
  NORMAL,
  REGISTER_TRACKS,
  WRITING_TRACKS,
  SCANNING_TRACKS,
  PATH_FINDING
};
enum AutoMode { AUTO_IDLE, AUTO_MOVING, AUTO_WAITING, AUTO_DEPARTING };

enum TrainType { STEAM, DIESEL, ELECTRIC };

struct VariableData {
  Tags tags;
};

struct TrainOptions {
  TrainType trainType = STEAM;

  bool positioned = false;
  bool include = true;
  float length = 0.0;

  float percentAlongTrack =
      0.0;  // Used to determine how far along the train is on a current track
  // Options

  float speed = 0.0;
  int minPwm;
  float lowAudioOffset;
  float highAudioOffset;
  float ambianceSoundVolume;

  float movementSoundVolume;

  // name;
  String name;
  bool updateOptions;
  bool clearOptions;
  bool hasLoadedPrefs;
};
struct TrainState {
  // Audio
  bool ambianceAudioState;
  bool movementAudioState;

  float movementAudioPitch;
  float movementAudioSpeed;

  float ambianceAudioPitch;
  float ambianceAudioSpeed;

  // Speed
  volatile int targetSpeed;
  int userSpeed;
  float currentSpeed;

  // Ramp
  unsigned long rampTime;
  unsigned long rampStartTime;
  int rampStartSpeed;
  int lastTargetSpeed;
  // location
  Uid destinationUid;
  Uid currentUid;

  // Path finding
  Uids path;

  // display status label
  String statusLabelText;

  // Automatic mode
  bool autoState;
  AutoMode autoMode;

  // Scanner
  ScannerMode scannerMode;
  ScannerMode previousScanMode;

  String scannerStatusLabelText;
  // path find
  String pathFinderStatusText;

  // ACCESSORYs
  bool accessory1State;
  bool accessory2State;
  bool accessory3State;
  bool accessory4State;
};

// TODO make generic single item and multiple item type to extend tag track
// train etc objects to reduce code duplication
// TODO make it so there is only STEAM, Curved, and bumper then when creating
// things like a switch or cross you just combine the concepts into one (do
// before auto driving)
class Train {
 public:
  Train() = default;
  Train(bool& success, JsonObject doc, bool condensedJson = false) {}
  Train(TrainType type, float length, float percentAlongTrack, Uid entranceAUid,
        Uid exitAUid, Uid connectEntranceAUid = Uid(),
        Uid connectExitAUid = Uid(), bool dontAdd = false) {
    this->trainOptions.length = length;
    this->trainOptions.percentAlongTrack = percentAlongTrack;
    // this->radius = radius;
    // this->branchAngle = branchAngle;
    // this->branchRadius = branchRadius;
    // this->branchLength = branchLength;
    // this->direction = direction;
    this->trainOptions.trainType = type;
    this->trainOptions.include = !dontAdd;
    // this->activeDirection = activeDirection;
    // this->occupied=  false;

    this->trainOptions.positioned = false;
    this->variableData.tags.addTag(
        Tag(entranceAUid, connectEntranceAUid, Point()));
    this->variableData.tags.addTag(Tag(exitAUid, connectExitAUid, Point()));
    // tags.addTag(Tag(entranceBUid, connectEntranceBUid, Point()));
    // tags.addTag(Tag(exitBUid, connectExitBUid, Point()));
    setTagPositions();
  }

  // void toByte(char*& stateDataPtr, char*& variableDataPtr,
  //             size_t& variableDataSize) {
  //   // Sending Side

  //   /* code */
  //   stateDataPtr = new char[sizeof(trainState) + variableDataSize];
  //   memcpy(stateDataPtr, &trainState, sizeof(trainState));
  //   variableData.tags.toByte(variableDataPtr, variableDataSize);
  //   // memcpy(variableDataPtr, &variableData, variableDataSize);

  //   // Receiving Side
  // }

  // bool fromByte(char*& stateDataPtr, char*& variableDataPtr,
  //               size_t& variableDataSize) {
  //   try {
  //     memcpy(&trainState, stateDataPtr, sizeof(trainState));
  //     variableData.tags.fromByte(variableDataPtr, variableDataSize);
  //     return true;
  //   } catch (const std::exception& e) {
  //     Serial.println("error");
  //     std::cerr << e.what() << '\n';
  //     return false;
  //   }
  // }

  void toCondensedJson(JsonObject& obj) {
    // ACCESSORYs
    JsonObject state = obj["s"].to<JsonObject>();

    state["a1"] = trainState.accessory1State;
    state["a2"] = trainState.accessory2State;
    state["a3"] = trainState.accessory3State;
    state["a4"] = trainState.accessory4State;

    // Automatic mode
    state["aS"] = trainState.autoState;
    state["aM"] = trainState.autoMode;

    // Scanner
    state["sm"] = trainState.scannerMode;
    state["psm"] = trainState.previousScanMode;

    state["sslt"] = trainState.scannerStatusLabelText;
    state["pfst"] = trainState.pathFinderStatusText;
    // display status label
    state["slt"] = trainState.statusLabelText;
    // Audio
    state["aas"] = trainState.ambianceAudioState;
    state["mas"] = trainState.movementAudioState;

    state["map"] = trainState.movementAudioPitch;
    state["masp"] = trainState.movementAudioSpeed;

    state["aap"] = trainState.ambianceAudioPitch;
    state["aasp"] = trainState.ambianceAudioSpeed;

    // Speed
    state["USP"] = trainState.userSpeed;
    // Ramp
    state["rt"] = trainState.rampTime;

    // location

    state["du"] = trainState.destinationUid.toString();
    state["cu"] = trainState.currentUid.toString();

    // Path find
    JsonObject path = state["pth"].to<JsonObject>();
    ;
    trainState.path.toCondensedJson(path);

    // Options
    JsonObject options = obj["o"].to<JsonObject>();

    options["mp"] = trainOptions.minPwm;
    options["lao"] = trainOptions.lowAudioOffset;
    options["hao"] = trainOptions.highAudioOffset;
    options["asv"] = trainOptions.ambianceSoundVolume;
    options["msv"] = trainOptions.movementSoundVolume;

    // name
    options["n"] = trainOptions.name;
    options["uo"] = trainOptions.updateOptions;
    options["co"] = trainOptions.clearOptions;
    // char* stateDataPtr = "";
    // char* variableDataPtr = "";

    // size_t variableDataSize = 0;
    // toByte(stateDataPtr, variableDataPtr, variableDataSize);
    // obj["s"] = stateDataPtr;
    // obj["v"] = variableDataPtr;

    // obj["vs"] = variableDataSize;
  }

  bool fromCondensedJson(JsonObject& obj) {
    try {
      if (obj.isNull()) {
        Serial.println("jsonToTrack: JSON object is null");
        return false;
      }

      JsonObject options = obj["o"].as<JsonObject>();

      if (options.isNull()) {
        Serial.println("Train JSON missing options");
        return false;
      }
      // Options
      trainOptions.minPwm =
          options["mp"].is<float>() ? options["mp"].as<float>() : 0.0;
      trainOptions.lowAudioOffset =
          options["lao"].is<float>() ? options["lao"].as<float>() : 0.0;
      trainOptions.highAudioOffset =
          options["hao"].is<float>() ? options["hao"].as<float>() : 0.0;
      trainOptions.ambianceSoundVolume =
          options["asv"].is<float>() ? options["asv"].as<float>() : 0.0;
      trainOptions.movementSoundVolume =
          options["msv"].is<float>() ? options["msv"].as<float>() : 0.0;

      // name
      trainOptions.name =
          options["n"].is<const char*>() ? options["n"].as<const char*>() : "";
      trainOptions.updateOptions =
          options["uo"].is<bool>() ? options["uo"].as<bool>() : false;

      trainOptions.clearOptions =
          options["co"].is<bool>() ? options["co"].as<bool>() : false;

      JsonObject state = obj["s"].as<JsonObject>();

      if (state.isNull()) {
        Serial.println("Train JSON missing state");
        return false;
      }
      trainState.accessory1State =
          state["a1"].is<bool>() ? state["a1"].as<bool>() : 0;
      trainState.accessory2State =
          state["a2"].is<bool>() ? state["a2"].as<bool>() : 0;
      trainState.accessory3State =
          state["a3"].is<bool>() ? state["a3"].as<bool>() : 0;
      trainState.accessory4State =
          state["a4"].is<bool>() ? state["a4"].as<bool>() : 0;

      // Automatic mode
      trainState.autoState =
          state["aS"].is<bool>() ? state["aS"].as<bool>() : 0;
      trainState.autoMode =
          state["aM"].is<AutoMode>() ? state["aM"].as<AutoMode>() : AUTO_IDLE;

      // Scanner
      trainState.scannerMode = state["sm"].is<ScannerMode>()
                                   ? state["sm"].as<ScannerMode>()
                                   : NORMAL;
      trainState.previousScanMode = state["psm"].is<ScannerMode>()
                                        ? state["psm"].as<ScannerMode>()
                                        : NORMAL;

      trainState.scannerStatusLabelText = state["sslt"].is<const char*>()
                                              ? state["sslt"].as<const char*>()
                                              : "";
      trainState.pathFinderStatusText = state["pfst"].is<const char*>()
                                            ? state["pfst"].as<const char*>()
                                            : "";

      // display status label
      trainState.statusLabelText =
          state["slt"].is<const char*>() ? state["slt"].as<const char*>() : "";
      // Audio
      trainState.ambianceAudioState =
          state["aas"].is<bool>() ? state["aas"].as<bool>() : false;
      trainState.movementAudioState =
          state["mas"].is<bool>() ? state["mas"].as<bool>() : false;

      trainState.movementAudioPitch =
          state["map"].is<float>() ? state["map"].as<float>() : 0.0;
      trainState.movementAudioSpeed =
          state["masp"].is<float>() ? state["masp"].as<float>() : 0.0;

      trainState.ambianceAudioPitch =
          state["aap"].is<float>() ? state["aap"].as<float>() : 0.0;
      trainState.ambianceAudioSpeed =
          state["aasp"].is<float>() ? state["aasp"].as<float>() : 0.0;

      // Speed

      trainState.userSpeed =
          state["USP"].is<int>() ? state["USP"].as<int>() : 0;

      // Ramp
      trainState.rampTime = state["rt"].is<unsigned long>()
                                ? state["rt"].as<unsigned long>()
                                : 0.0;

      // location

      trainState.destinationUid.fromString(
          state["du"].is<const char*>() ? state["du"].as<const char*>() : "");
      trainState.currentUid.fromString(
          state["cu"].is<const char*>() ? state["cu"].as<const char*>() : "");

      // Path find
      JsonObject path = state["pth"].to<JsonObject>();

      trainState.path.fromCondensedJson(path);

      // char* stateDataPtr = "";
      // char* variableDataPtr = "";

      // size_t variableDataSize = 0;
      // toByte(stateDataPtr, variableDataPtr, variableDataSize);
      // obj["s"] = stateDataPtr;
      // obj["v"] = variableDataPtr;

      // obj["vs"] = variableDataSize;
      return setTagPositions();

    } catch (const std::exception& e) {
      Serial.println("error");
      std::cerr << e.what() << '\n';
      return false;
    }
  }

  Tags& getTags() { return variableData.tags; }

  const Tags& getTags() const { return variableData.tags; }

  bool getAccessory1State() const { return trainState.accessory1State; }

  void setAccessory1State(bool state) { trainState.accessory1State = state; }

  bool getAccessory2State() const { return trainState.accessory2State; }

  void setAccessory2State(bool state) { trainState.accessory2State = state; }

  bool getAccessory3State() const { return trainState.accessory3State; }

  void setAccessory3State(bool state) { trainState.accessory3State = state; }

  bool getAccessory4State() const { return trainState.accessory4State; }

  void setAccessory4State(bool state) { trainState.accessory4State = state; }

  bool getAutoState() const { return trainState.autoState; }

  void setAutoState(bool state) { trainState.autoState = state; }

  AutoMode getAutoMode() const { return trainState.autoMode; }

  void setAutoMode(AutoMode mode) { trainState.autoMode = mode; }

  // -------------------------
  // Scanner mode
  // -------------------------
  ScannerMode getScannerMode() { return trainState.scannerMode; }
  void setScannerMode(ScannerMode newScannerMode) {
    trainState.previousScanMode = trainState.scannerMode;
    trainState.scannerMode = newScannerMode;
  }

  ScannerMode getPreviousScannerMode() { return trainState.previousScanMode; }

  void setScannerStatusLabelText(String scannerStatusLabelText_) {
    // Serial.print("Scanner status ");
    // Serial.println(scannerStatusLabelText_);
    trainState.scannerStatusLabelText = scannerStatusLabelText_;
  }
  String getScannerStatusLabelText() {
    return trainState.scannerStatusLabelText;
  }

  void setPathFinderStatusText(String pathFinderStatusText_) {
    // Serial.print("Path Finder status ");
    // Serial.println(pathFinderStatusText_);
    trainState.pathFinderStatusText = pathFinderStatusText_;
  }
  String getPathFinderStatusText() { return trainState.pathFinderStatusText; }

  bool getAmbianceAudioState() const { return trainState.ambianceAudioState; }

  void setAmbianceAudioState(bool state) {
    trainState.ambianceAudioState = state;
  }

  bool getMovementAudioState() const { return trainState.movementAudioState; }

  void setMovementAudioState(bool state) {
    trainState.movementAudioState = state;
  }

  bool getAudioState() const {
    return trainState.movementAudioState && trainState.ambianceAudioState;
  }

  void setAudioState(bool state) {
    trainState.movementAudioState = state;
    trainState.ambianceAudioState = state;
  }

  void setMovementAudioPitch(float pitch) {
    trainState.movementAudioPitch = pitch;
  }
  void setMovementAudioSpeed(float speed) {
    trainState.movementAudioSpeed = speed;
  }
  void setAmbianceAudioPitch(float pitch) {
    trainState.ambianceAudioPitch = pitch;
  }
  void setAmbianceAudioSpeed(float speed) {
    trainState.ambianceAudioSpeed = speed;
  }

  float getMovementAudioPitch() { return trainState.movementAudioPitch; }
  float getMovementAudioSpeed() { return trainState.movementAudioSpeed; }
  float getAmbianceAudioPitch() { return trainState.ambianceAudioPitch; }
  float getAmbianceAudioSpeed() { return trainState.ambianceAudioSpeed; }

  // Speed

  int getTargetSpeed() const { return trainState.targetSpeed; }

  void setTargetSpeed(int speed) { trainState.targetSpeed = speed; }

  int getUserSpeed() const { return trainState.userSpeed; }

  void setUserSpeed(int speed) { trainState.userSpeed = speed; }

  float getCurrentSpeed() const { return trainState.currentSpeed; }

  void setCurrentSpeed(float speed) { trainState.currentSpeed = speed; }

  unsigned long getRampTime() const { return trainState.rampTime; }

  void setRampTime(unsigned long time) { trainState.rampTime = time; }

  unsigned long getRampStartTime() const { return trainState.rampStartTime; }

  void setRampStartTime(unsigned long time) { trainState.rampStartTime = time; }

  int getRampStartSpeed() const { return trainState.rampStartSpeed; }

  void setRampStartSpeed(int speed) { trainState.rampStartSpeed = speed; }

  // -------------------------
  // Speed
  // -------------------------

  int getLastTargetSpeed() const { return trainState.lastTargetSpeed; }

  void setLastTargetSpeed(int speed) { trainState.lastTargetSpeed = speed; }

  void setPath(Uids path_) { trainState.path = path_; }
  Uids& getPath() { return trainState.path; }

  // -------------------------
  // display
  // -------------------------
  String getStatusLabelText() { return trainState.statusLabelText; }
  void setStatusLabelText(String statusLabelText_) {
    trainState.statusLabelText = statusLabelText_;
  }
  Uid getDestinationUid() { return trainState.destinationUid; };
  void setDestinationUid(Uid destinationUid_) {
    trainState.destinationUid = destinationUid_;
  };

  Uid getCurrentUid() { return trainState.currentUid; };
  void setCurrentUid(Uid currentUid_) { trainState.currentUid = currentUid_; };

  // Options

  void setLength(float length_) { trainOptions.length = length_; }
  float getLength() const { return trainOptions.length; }

  void setPositioned(bool positioned_) {
    trainOptions.positioned = positioned_;
  }
  const bool getPositioned() const { return trainOptions.positioned; }

  void setInclude(bool include_) { trainOptions.include = include_; }
  const bool getInclude() const { return trainOptions.include; }

  void setTrainType(TrainType trainType_) {
    trainOptions.trainType = trainType_;
  }
  TrainType getTrainType() { return trainOptions.trainType; }

  const TrainType getTrainType() const { return trainOptions.trainType; }

  int getMinPwm() { return trainOptions.minPwm; };
  void setMinPwm(int minPwm_) { trainOptions.minPwm = minPwm_; };

  float getLowAudioOffset() { return trainOptions.lowAudioOffset; };
  void setLowAudioOffset(float lowAudioOffset_) {
    trainOptions.lowAudioOffset = lowAudioOffset_;
  };

  float getHighAudioOffset() { return trainOptions.highAudioOffset; };
  void setHighAudioOffset(float highAudioOffset_) {
    trainOptions.highAudioOffset = highAudioOffset_;
  };
  float getAmbianceSoundVolume() { return trainOptions.ambianceSoundVolume; };
  void setAmbianceSoundVolume(float ambianceSoundVolume_) {
    trainOptions.ambianceSoundVolume = ambianceSoundVolume_;
  };
  float getMovementSoundVolume() { return trainOptions.movementSoundVolume; };
  void setMovementSoundVolume(float movementSoundVolume_) {
    trainOptions.movementSoundVolume = movementSoundVolume_;
  };

  void setName(String name_) { trainOptions.name = name_; }
  const String& getName() const { return trainOptions.name; }

  void setUpdateOptionsState(bool updateOptions_) {
    trainOptions.updateOptions = updateOptions_;
  }
  const bool getUpdateOptionsState() { return trainOptions.updateOptions; }

  void setClearOptionsState(bool clearOptions_) {
    trainOptions.clearOptions = clearOptions_;
  }
  const bool getClearOptionsState() { return trainOptions.clearOptions; }

  void setHasLoadedPrefsState(bool hasLoadedPrefs_) {
    trainOptions.hasLoadedPrefs = hasLoadedPrefs_;
  }
  const bool getHasLoadedPrefsState() { return trainOptions.hasLoadedPrefs; }

  void initDefaults() {
    Serial.println("reset train");

    // ACCESSORYs
    trainState.accessory1State = false;
    trainState.accessory2State = false;
    trainState.accessory3State = false;
    trainState.accessory4State = false;

    // Automatic mode
    trainState.autoState = false;
    trainState.autoMode = AUTO_IDLE;

    // Scanner
    trainState.scannerMode = NORMAL;
    trainState.previousScanMode = NORMAL;

    trainState.scannerStatusLabelText = "";
    trainState.pathFinderStatusText = "";

    // Audio
    trainState.ambianceAudioState = false;
    trainState.movementAudioState = true;

    trainState.movementAudioPitch = 0;
    trainState.movementAudioSpeed = 0;

    trainState.ambianceAudioPitch = 0;
    trainState.ambianceAudioSpeed = 0;

    // Speed

    trainState.userSpeed = 0;

    // Ramp
    trainState.rampTime = 0;

    // display status label
    trainState.statusLabelText = "NO PEER3";

    // location

    trainState.destinationUid.clear();
    trainState.currentUid.clear();

    // Path find
    trainState.path.clear();

    // Options
    trainOptions.minPwm = 100;
    trainOptions.lowAudioOffset = 1.0f;
    trainOptions.highAudioOffset = 2.0f;
    trainOptions.ambianceSoundVolume = 0.25;
    trainOptions.movementSoundVolume = 1.0;

    // name
    trainOptions.name = "No name";
    trainOptions.updateOptions = false;
    trainOptions.clearOptions = false;
    trainOptions.hasLoadedPrefs = false;
    
  }

  // Equality operator for comparing two Train objects
  bool operator==(const Train& other) const {
    // TODO should we just use a to json?
    if (!areFloatsEqual(trainOptions.trainType, other.trainOptions.trainType)) {
      return false;
    }
    if (!areFloatsEqual(trainOptions.length, other.trainOptions.length)) {
      return false;
    }
    if (!areFloatsEqual(trainOptions.percentAlongTrack,
                        other.trainOptions.percentAlongTrack)) {
      return false;
    }
    if (trainOptions.include != other.trainOptions.include) {
      return false;
    }
    if (trainOptions.positioned != other.trainOptions.positioned) {
      return false;
    }
    //  if (occupied != other.occupied) {
    //   return false;
    // }

    // Compare tags
    if (variableData.tags != other.variableData.tags) {
      return false;
    }

    return true;
  }
  bool operator!=(const Train& other) const { return !(*this == other); }

  bool stringToTrainType(const char*& type, TrainType& trainType) {
    if (type == nullptr) {
      type = "STEAM";
    }

    if (strcmp(type, "STEAM") == 0) {
      trainType = STEAM;

      // } else if (strcmp(type, "CURVED") == 0) {
      //   trainType = CURVED;

      // } else if (strcmp(type, "SWITCH") == 0) {
      //   trainType = SWITCH;

      // } else if (strcmp(type, "BUMPER") == 0) {
      //   trainType = BUMPER;

      // } else if (strcmp(type, "CROSS") == 0) {
      //   trainType = CROSS;

      // } else if (strcmp(type, "STATION") == 0) {
      //   trainType = STATION;

    } else {
      Serial.print("jsonToTrain: Unknown train type: ");

      Serial.println(type);

      return false;
    }
    return true;
  }

  /**
   * Returns a simple string representation of the train for quick debugging.
   * Call this using: Serial.println(train.toString());
   */
  String toString() const {
    // printTrain();
    return String("Train: ") + String(trainTypeToString(trainOptions.trainType))
        // +
        //        " | Len: " + std::to_string(length) +
        //        " | Rad: " + std::to_string(radius) +
        //        " | Dir: " + String(direction ? "CW" : "CCW")
        ;
  }

  const char* trainTypeToString() const {
    return trainTypeToString(trainOptions.trainType);
  }

  const char* trainTypeToString(TrainType type) const {
    switch (type) {
      case STEAM:
        return "STEAM";

        // case CURVED:
        //   return "CURVED";

        // case SWITCH:
        //   return "SWITCH";

        // case BUMPER:
        //   return "BUMPER";

        // case CROSS:
        //   return "CROSS";
        // case STATION:
        //   return "STATION";

      default:
        return "UNKNOWN";
    }
  }

  /**
   * @brief position the unpositionfd train by using the source tag as a
   * starting point to manipulate the destinationTag
   *
   * @param sourceTag
   * @param destinationTag
   */
  void calculatePoseFromSourceTag(Tag& sourceTag, Tag* destinationTag) {
    // TODO find way to make train be positioned relative to a track based on if
    // its located halfway in train or other amount? like with percentAlongTrack
    if (destinationTag == nullptr) return;

    const Point originalDestination = destinationTag->getPoint();
    const Point target = sourceTag.getPoint();

    // Outward-facing headings must oppose each other.
    float rotation =
        (target.getHeading() + 180.0f) - originalDestination.getHeading();

    while (rotation >= 360.0f) rotation -= 360.0f;
    while (rotation < 0.0f) rotation += 360.0f;

    for (Tag& tag : variableData.tags) {
      tag.getPoint().transformPoint(originalDestination, target, rotation);
    }
    // Serial.println("positioned train");
    trainOptions.positioned = true;
  }

 private:
  bool setTagPositions() {
    if (variableData.tags.size() < 2) return true;
    Tag& entranceTag = variableData.tags[0];
    Tag& exitTag = variableData.tags[1];
    entranceTag.addInternalConnectedTagUid(exitTag.getUid());
    exitTag.addInternalConnectedTagUid(entranceTag.getUid());
    entranceTag.setPoint(Point(0.0f, 0.0f, 180.0f));
    exitTag.setPoint(Point(trainOptions.length, 0.0f, 0.0f));
    return true;
  }

  TrainState trainState;
  TrainOptions trainOptions;
  VariableData variableData;
  /*

   * Position in the global train map.
   */
};

#endif  // TRAIN_H
