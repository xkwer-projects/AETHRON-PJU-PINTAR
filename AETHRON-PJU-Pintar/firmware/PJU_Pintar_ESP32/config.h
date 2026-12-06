#pragma once

const char* WIFI_SSID = "NAMA_WIFI";
const char* WIFI_PASS = "PASSWORD_WIFI";
const char* AP_SSID   = "AETHRON";
const char* AP_PASS   = "12345678";

const bool FORCE_AP_MODE = true;

const int LDR_PIN        = 34;
const int PIR_PINS[3]    = {27, 26, 25};
const int LED_PINS[3]    = {18, 19, 23};
const int I2C_SDA        = 21;
const int I2C_SCL        = 22;

const uint32_t PWM_FREQ  = 5000;
const uint8_t  PWM_RES   = 10;
const uint32_t PWM_MAX   = (1 << PWM_RES) - 1;

const float LEVEL_OFF    = 0.0f;
const float LEVEL_STBY   = 30.0f;
const float LEVEL_ASSIST = 70.0f;
const float LEVEL_FULL   = 100.0f;

const unsigned long HOLD_MS        = 5000;
const unsigned long DIR_WINDOW_MS  = 6000;
const unsigned long DAYNIGHT_DEBOUNCE_MS = 3000;
const unsigned long RAMP_TICK_MS   = 15;
const float RAMP_UP_STEP           = 5.0f;
const float RAMP_DOWN_STEP         = 0.3f;

const bool  LDR_DARK_IS_HIGH = true;
const float NIGHT_ON_PCT     = 60.0f;
const float NIGHT_OFF_PCT    = 40.0f;

const float DEFAULT_I100_MA_PER_LAMP = 12.0f;
const float FAULT_RATIO              = 0.5f;
const float FAULT_MIN_EXPECTED_MA    = 3.0f;
const unsigned long FAULT_CONFIRM_MS = 3000;

#define SCREEN_W 128
#define SCREEN_H 64
#define OLED_ADDR 0x3C
