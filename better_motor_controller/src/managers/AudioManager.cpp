
#include "AudioManager.h"
AudioManager::AudioManager() {}

void AudioManager::setupAudio() {
  if (!player.begin()) {
    CLOGE << "AudioPlayer initialization failed";
  }
  movementSound = player.play(__MOVEMENT_AUDIO_PCM, __MOVEMENT_AUDIO_PCM_LEN,
                              __MOVEMENT_AUDIO_PCM_LOOP, false);

  ambianceSound = player.play(__AMBIANCE_AUDIO_PCM, __AMBIANCE_AUDIO_PCM_LEN,
                              __AMBIANCE_AUDIO_PCM_LOOP, false);

  player.stopAll();

  player.setVolume(ambianceSound, app.getCurrentTrain()->getAmbianceSoundVolume());
  player.setVolume(movementSound, app.getCurrentTrain()->getMovementSoundVolume());
}

void AudioManager::updateAudioState() {
  updateAmbianceAudioState();
  updateMovementAudioState();
}

void AudioManager::updateAmbianceAudioState() {
  player.setVolume(ambianceSound, app.getCurrentTrain()->getAmbianceSoundVolume());
  if (app.getCurrentTrain()->getAmbianceAudioState()) {
    if (!player.isPlaying(ambianceSound)) {
      if (player.resume(ambianceSound)) {
        Serial.println("AMBIANCE AUDIO ON");
      } else {
        Serial.println("AMBIANCE AUDIO FAILED");
      }
    }
  } else {
    if (player.isPlaying(ambianceSound)) {
      player.stop(ambianceSound);
      Serial.println("AMBIANCE AUDIO OFF");
    }
  }
}

void AudioManager::updateMovementAudioState() {
  player.setVolume(movementSound, app.getCurrentTrain()->getMovementSoundVolume());

  const float speed = std::abs((app.getCurrentTrain()->getCurrentSpeed()));
  if (app.getCurrentTrain()->getMovementAudioState() && speed != 0) {
    if (!player.isPlaying(movementSound)) {
      if (player.resume(movementSound)) {
        Serial.println("MOVEMENT AUDIO ON");
      } else {
        Serial.println("MOVEMENT AUDIO FAILED");
      }
    }
  } else {
    if (player.isPlaying(movementSound)) {
      player.stop(movementSound);
      Serial.println("MOVEMENT AUDIO OFF");
    }

    return;
  }

  player.setSpeed(movementSound,
                  mapValue(speed, MIN_PWM, MAX_PWM, app.getCurrentTrain()->getLowAudioOffset(),
                           app.getCurrentTrain()->getHighAudioOffset()));

  player.setPitch(movementSound,
                  mapValue(speed, MIN_PWM, MAX_PWM, app.getCurrentTrain()->getHighAudioOffset(),
                           app.getCurrentTrain()->getLowAudioOffset()) /
                      12.0f);
}
