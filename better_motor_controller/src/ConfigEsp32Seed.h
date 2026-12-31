#pragma once

#include <Arduino.h>

// =====================================================
// HARDWARE - Seeed XIAO ESP32-C5
// =====================================================

// MOTOR PWM
constexpr int ENA = 1;
constexpr int IN1 = 0;
constexpr int IN2 = 25;

// LED / ACCESSORY PWM
constexpr int ACCESSORY1_PIN = 7;
constexpr int ACCESSORY2_PIN = 9;
constexpr int ACCESSORY3_PIN = 3;
constexpr int ACCESSORY4_PIN = 4;

// NFC UART (PN532)
// ESP32 RX connects to PN532 TXD
// ESP32 TX connects to PN532 RXD
constexpr int PN532_RX = 12;
constexpr int PN532_TX = 11;

// PWM
constexpr int freq = 15000;
constexpr int ledChannel = 0;
constexpr int resolution = 8;

constexpr uint16_t WEB_SERVER_PORT = 80;

constexpr size_t SERIAL_BUFFER_SIZE = 12000;

// ============================================================
// I2S configuration for NS4168
// Uses rear JTAG GPIO pads
// ============================================================

// constexpr int I2S_BCLK = 7;   // Blue
// constexpr int I2S_WS   = 23;   // Green
// constexpr int I2S_DOUT = 24;   // Yellow
constexpr int I2S_BCLK = 23;
constexpr int I2S_WS = 24;
constexpr int I2S_DOUT = 10;