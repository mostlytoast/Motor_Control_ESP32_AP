#pragma once

#include <Arduino.h>
// change import for audio files here:

// =====================================================
// HARDWARE
// =====================================================

// MOTOR
constexpr int ENA = 14;
constexpr int IN1 = 13;
constexpr int IN2 = 12;
// LED
constexpr int ACCESSORY1_PIN = 11;
constexpr int ACCESSORY2_PIN = 10;
constexpr int ACCESSORY3_PIN = 9;
constexpr int ACCESSORY4_PIN = 8;
// NFC
constexpr int PN532_RX = 18;  // goes to txd on nfc
constexpr int PN532_TX = 17;  // goes to rxd on nfc

// PWM
constexpr int freq = 15000;
constexpr int ledChannel = 0;
constexpr int resolution = 8;
constexpr uint16_t WEB_SERVER_PORT = 80;

constexpr size_t APP_SERIAL_BUFFER_SIZE = 12000;

// ============================================================
// I2S configuration
// ============================================================

constexpr int I2S_BCLK = 4;   // blue
constexpr int I2S_WS = 5;     // green
constexpr int I2S_DOUT = 41;  // yellow
