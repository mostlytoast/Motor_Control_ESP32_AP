
#ifndef TRAINS_HPP
#define TRAINS_HPP

#include <algorithm>
#include <vector>

#include "../SharedConfig.h"
#include "Train.hpp"

class Trains {
 protected:
  static constexpr uint8_t MAX_TRAINS = 100;

 public:
  Trains() { trains.reserve(MAX_TRAINS); }

  const Train* findTrainByUid(Uid uid) const {
    if (!uid.isValid()) return nullptr;

    for (const Train& train : trains) {
      if (train.getTags().findTagByUid(uid) != nullptr) {
        return &train;
      }
    }

    return nullptr;
  }

  Train* findTrainByUid(Uid uid) {
    if (!uid.isValid()) return nullptr;

    for (Train& train : trains) {
      if (train.getTags().findTagByUid(uid) != nullptr) {
        return &train;
      }
    }

    return nullptr;
  }
  bool isFull() { return trains.size() >= MAX_TRAINS; }
  Tag* findTagByUid(Uid uid) {
    if (!uid.isValid()) return nullptr;

    for (Train& train : trains) {
      for (Tag& tag : train.getTags()) {
        if (tag.getUid().isValid() && tag.getUid().equals(uid)) {
          return &tag;
        }
      }
    }

    return nullptr;
  }

  const Tag* findTagByUid(Uid uid) const {
    if (!uid.isValid()) return nullptr;

    for (const Train& train : trains) {
      for (const Tag& tag : train.getTags()) {
        if (tag.getUid().isValid() && tag.getUid().equals(uid)) {
          return &tag;
        }
      }
    }

    return nullptr;
  }

  void addTrain(const Train& train) { trains.emplace_back(train); }

  bool removeTrain(const Train* train) {
    if (!train) return false;

    auto it = std::find_if(trains.begin(), trains.end(),
                           [train](const Train& p) { return p == *train; });

    if (it != trains.end()) {
      trains.erase(it);
      return true;
    }

    return false;
  }

  bool doUidsBelongToSameTrain(const Uid& uidA, const Uid& uidB) {
    Train* train = findTrainByUid(uidA);
    if (!train) return false;

    for (const Tag& tag : train->getTags()) {
      if (tag.getUid().equals(uidB)) {
        return true;
      }
    }

    return false;
  }

  bool doesTrainExist(Uid uid) { return findTrainByUid(uid) != nullptr; }

  size_t size() const { return trains.size(); }

  bool empty() const { return trains.empty(); }

  void clear() { trains.clear(); }

  Train& operator[](size_t idx) { return trains[idx]; }

  const Train& operator[](size_t idx) const { return trains[idx]; }

  auto begin() { return trains.begin(); }
  auto end() { return trains.end(); }

  auto begin() const { return trains.begin(); }
  auto end() const { return trains.end(); }

  void emplace_back(const Train& train) { trains.emplace_back(train); }
  Train& back() { return trains.back(); }

  const Train& back() const { return trains.back(); }

  bool operator==(const Trains& other) const {
    if (trains.size() != other.trains.size()) return false;
    for (size_t i = 0; i < trains.size(); ++i) {
      if (trains[i] != other.trains[i]) {
        return false;
      }
    }
    return true;
  }

  bool operator!=(const Trains& other) const { return !(*this == other); }

 private:
  std::vector<Train> trains;
};

extern Trains trains;

#endif
