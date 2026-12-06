#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_INA219.h>

#include "config.h"
#include "dashboard_html.h"

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);
Adafruit_INA219 ina219;
WebServer server(80);
DNSServer dnsServer;
bool apMode = false;

bool oledOk = false, inaOk = false;

bool isNight = false;
float darknessPct = 0;
unsigned long dnChangeSince = 0;

bool pirPrev[3] = {false, false, false};
bool pirNow[3]  = {false, false, false};
unsigned long lastMotion[3] = {0, 0, 0};
bool hasMotion[3] = {false, false, false};
int  lastTriggerPole = -1;
unsigned long lastTriggerTime = 0;
int  direction = 0;
unsigned long directionTime = 0;
int  lastDir = +1;
int  curPole = -1;

float targetPct[3] = {0, 0, 0};
float curPct[3]    = {0, 0, 0};
unsigned long lastRampTick = 0;
unsigned long lastChange = 0;

float busV = 0, curMa = 0, powMw = 0;
float energyWh = 0, baselineWh = 0;
float i100PerLampMa = DEFAULT_I100_MA_PER_LAMP;
float p100AllMw = 3 * DEFAULT_I100_MA_PER_LAMP * 5.0f;
bool calibrated = false;
unsigned long lastPowerRead = 0;

int calState = 0;
unsigned long calStart = 0;
float calSumI = 0, calSumV = 0; int calN = 0;
String calMessage = "";

bool fault = false;
unsigned long faultSince = 0;

unsigned long lastOled = 0;
String ipStr = "-";

void pwmInit() {
  for (int i = 0; i < 3; i++) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(LED_PINS[i], PWM_FREQ, PWM_RES);
#else
    ledcSetup(i, PWM_FREQ, PWM_RES);
    ledcAttachPin(LED_PINS[i], i);
#endif
  }
}

void pwmWrite(int i, uint32_t duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(LED_PINS[i], duty);
#else
  ledcWrite(i, duty);
#endif
}

float readDarknessPct() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(LDR_PIN);
  float raw = sum / 16.0f;
  float pct = raw * 100.0f / 4095.0f;
  return LDR_DARK_IS_HIGH ? pct : 100.0f - pct;
}

void updateDayNight() {
  darknessPct = readDarknessPct();
  bool wantNight = isNight;
  if (!isNight && darknessPct >= NIGHT_ON_PCT)  wantNight = true;
  if (isNight  && darknessPct <= NIGHT_OFF_PCT) wantNight = false;

  if (wantNight != isNight) {
    if (dnChangeSince == 0) dnChangeSince = millis();
    if (millis() - dnChangeSince >= DAYNIGHT_DEBOUNCE_MS) {
      isNight = wantNight;
      dnChangeSince = 0;
      Serial.printf("[LDR] Kondisi berubah -> %s\n", isNight ? "MALAM" : "SIANG");
    }
  } else {
    dnChangeSince = 0;
  }
}

void updatePIR() {
  unsigned long now = millis();
  for (int i = 0; i < 3; i++) {
    pirNow[i] = digitalRead(PIR_PINS[i]) == HIGH;
    if (pirNow[i]) {
      lastMotion[i] = now;
      hasMotion[i] = true;
    }

    if (pirNow[i] && !pirPrev[i]) {
      Serial.printf("[PIR] Gerakan di tiang %d\n", i + 1);
      if (lastTriggerPole >= 0 && lastTriggerPole != i &&
          (now - lastTriggerTime) < DIR_WINDOW_MS &&
          abs(i - lastTriggerPole) == 1) {
        direction = (i > lastTriggerPole) ? +1 : -1;
        directionTime = now;
        lastDir = direction;
        Serial.printf("[ARAH] %s\n", direction > 0 ? "Tiang 1 -> 3" : "Tiang 3 -> 1");
      }
      lastTriggerPole = i;
      curPole = i;
      lastTriggerTime = now;
    }
    pirPrev[i] = pirNow[i];
  }
  if (direction != 0 && (now - directionTime) > HOLD_MS) direction = 0;
}

void computeTargets() {
  unsigned long now = millis();

  if (calState == 1) {
    for (int i = 0; i < 3; i++) targetPct[i] = LEVEL_FULL;
    return;
  }

  if (!isNight) {
    for (int i = 0; i < 3; i++) targetPct[i] = LEVEL_OFF;
    return;
  }

  for (int i = 0; i < 3; i++) targetPct[i] = LEVEL_STBY;

  if (curPole >= 0 && (now - lastMotion[curPole]) < HOLD_MS) {
    targetPct[curPole] = LEVEL_FULL;
    int dir = (direction != 0) ? direction : lastDir;
    int ahead = curPole + dir;

    if ((ahead < 0 || ahead > 2) && direction == 0) ahead = curPole - dir;
    if (ahead >= 0 && ahead < 3) targetPct[ahead] = LEVEL_ASSIST;
  }
}

void rampLamps() {
  unsigned long now = millis();
  if (now - lastRampTick < RAMP_TICK_MS) return;
  lastRampTick = now;

  for (int i = 0; i < 3; i++) {
    float diff = targetPct[i] - curPct[i];
    if (fabs(diff) > 0.01f) {
      lastChange = now;
      if (diff > 0) curPct[i] = min(curPct[i] + RAMP_UP_STEP, targetPct[i]);
      else          curPct[i] = max(curPct[i] - RAMP_DOWN_STEP, targetPct[i]);
    }
    pwmWrite(i, (uint32_t)(curPct[i] * PWM_MAX / 100.0f + 0.5f));
  }
}

void updatePower() {
  if (!inaOk) return;
  unsigned long now = millis();
  if (now - lastPowerRead < 100) return;
  float dtH = (now - lastPowerRead) / 3600000.0f;
  lastPowerRead = now;

  float v = ina219.getBusVoltage_V() + ina219.getShuntVoltage_mV() / 1000.0f;
  float i = ina219.getCurrent_mA();
  if (i < 0) i = 0;
  float p = v * i;

  const float a = 0.2f;
  busV  = busV  * (1 - a) + v * a;
  curMa = curMa * (1 - a) + i * a;
  powMw = powMw * (1 - a) + p * a;

  if (calState == 0) {
    energyWh += (powMw / 1000.0f) * dtH;
    if (isNight) baselineWh += (p100AllMw / 1000.0f) * dtH;
  }

  if (calState == 1) {
    if (now - calStart > 1500) { calSumI += i; calSumV += v; calN++; }
    if (now - calStart > 3500) finishCalibration();
  }
}

void startCalibration() {
  if (!inaOk) { calMessage = "INA219 tidak terdeteksi"; return; }
  calState = 1; calStart = millis();
  calSumI = 0; calSumV = 0; calN = 0;
  calMessage = "Kalibrasi berjalan (3 lampu 100% selama 3,5 dtk)...";
  Serial.println("[KAL] Mulai kalibrasi");
}

void finishCalibration() {
  calState = 0;
  if (calN > 0) {
    float iAvg = calSumI / calN;
    float vAvg = calSumV / calN;
    if (iAvg < 1.0f) {
      calMessage = "Gagal: arus ~0 mA, periksa rangkaian lampu";
    } else {
      i100PerLampMa = iAvg / 3.0f;
      p100AllMw = iAvg * vAvg;
      baselineWh = energyWh;
      calibrated = true;
      calMessage = "Kalibrasi berhasil";
      Serial.printf("[KAL] I100 total=%.1f mA, P100=%.1f mW\n", iAvg, p100AllMw);
    }
  } else {
    calMessage = "Gagal: tidak ada sampel";
  }
}

void updateFault() {
  unsigned long now = millis();
  float sumEq = (curPct[0] + curPct[1] + curPct[2]) / 100.0f;
  float expected = i100PerLampMa * sumEq;
  bool settled = (now - lastChange) > 2000;

  if (inaOk && calState == 0 && settled &&
      expected > FAULT_MIN_EXPECTED_MA && curMa < expected * FAULT_RATIO) {
    if (faultSince == 0) faultSince = now;
    if (now - faultSince >= FAULT_CONFIRM_MS && !fault) {
      fault = true;
      Serial.println("[FAULT] Arus di bawah batas - kemungkinan lampu rusak/putus");
    }
  } else {
    faultSince = 0;
    if (fault) Serial.println("[FAULT] Kembali normal");
    fault = false;
  }
}

void updateOLED() {
  if (!oledOk || millis() - lastOled < 500) return;
  lastOled = millis();

  float saving = (baselineWh > 0.00001f) ? (1.0f - energyWh / baselineWh) * 100.0f : 0;
  if (saving < 0) saving = 0;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.printf("PJU PINTAR   %s", isNight ? "MALAM" : "SIANG");
  display.setCursor(0, 10);
  display.printf("L1:%3d L2:%3d L3:%3d", (int)(curPct[0] + 0.5f), (int)(curPct[1] + 0.5f), (int)(curPct[2] + 0.5f));
  display.setCursor(0, 20);
  display.printf("V:%.2fV I:%.1fmA", busV, curMa);
  display.setCursor(0, 30);
  display.printf("P:%.1f mW", powMw);
  display.setCursor(0, 40);
  display.printf("E:%.3fWh Hemat:%.0f%%", energyWh, saving);
  display.setCursor(0, 50);
  if (fault) display.print("!! LAMPU GANGGUAN !!");
  else       display.print(ipStr);
  display.display();
}

void handleRoot() { server.send_P(200, "text/html; charset=utf-8", DASHBOARD_HTML); }

void handleStatus() {
  float saving = (baselineWh > 0.00001f) ? (1.0f - energyWh / baselineWh) * 100.0f : 0;
  if (saving < 0) saving = 0;

  char buf[640];
  snprintf(buf, sizeof(buf),
    "{\"night\":%s,\"dark\":%.1f,\"dir\":%d,"
    "\"lamps\":[%.1f,%.1f,%.1f],\"pir\":[%s,%s,%s],"
    "\"v\":%.3f,\"i\":%.2f,\"p\":%.2f,"
    "\"e\":%.5f,\"eb\":%.5f,\"save\":%.2f,"
    "\"fault\":%s,\"calibrated\":%s,\"up\":%lu,\"cal\":\"%s\"}",
    isNight ? "true" : "false", darknessPct, direction,
    curPct[0], curPct[1], curPct[2],
    pirNow[0] ? "true" : "false", pirNow[1] ? "true" : "false", pirNow[2] ? "true" : "false",
    busV, curMa, powMw,
    energyWh, baselineWh, saving,
    fault ? "true" : "false", calibrated ? "true" : "false",
    millis() / 1000UL, calMessage.c_str());
  server.send(200, "application/json", buf);
}

void handleCalibrate() { startCalibration(); server.send(200, "text/plain", "OK"); }
void handleReset() { energyWh = 0; baselineWh = 0; server.send(200, "text/plain", "OK"); }

void handleNotFound() {
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

void startHotspot() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  delay(200);
  apMode = true;
  ipStr = WiFi.softAPIP().toString();
  dnsServer.start(53, "*", WiFi.softAPIP());
  Serial.printf("Mode hotspot '%s'. Dashboard: http://%s\n", AP_SSID, ipStr.c_str());
}

void setupWiFi() {
  if (FORCE_AP_MODE) { startHotspot(); return; }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan Wi-Fi");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
    delay(300); Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    ipStr = WiFi.localIP().toString();
    Serial.printf("\nTerhubung. Dashboard: http://%s\n", ipStr.c_str());
  } else {
    Serial.println("\nWi-Fi gagal.");
    startHotspot();
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== PJU Pintar ESP32 ===");

  for (int i = 0; i < 3; i++) pinMode(PIR_PINS[i], INPUT);
  analogReadResolution(12);
  pinMode(LDR_PIN, INPUT);
  pwmInit();
  for (int i = 0; i < 3; i++) pwmWrite(i, 0);

  Wire.begin(I2C_SDA, I2C_SCL);

  oledOk = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (oledOk) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);  display.println("PJU PINTAR");
    display.setCursor(0, 16); display.println("Menghubungkan Wi-Fi...");
    display.display();
  } else {
    Serial.println("OLED tidak terdeteksi");
  }

  inaOk = ina219.begin();
  if (inaOk) {
    ina219.setCalibration_16V_400mA();
    Serial.println("INA219 OK");
  } else {
    Serial.println("INA219 tidak terdeteksi");
  }

  setupWiFi();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/calibrate", HTTP_POST, handleCalibrate);
  server.on("/api/reset", HTTP_POST, handleReset);
  server.onNotFound(handleNotFound);
  server.begin();

  darknessPct = readDarknessPct();
  isNight = darknessPct >= NIGHT_ON_PCT;
  lastPowerRead = millis();
  lastChange = millis();
}

void loop() {
  if (apMode) dnsServer.processNextRequest();
  server.handleClient();

  updateDayNight();
  updatePIR();
  computeTargets();
  rampLamps();
  updatePower();
  updateFault();
  updateOLED();
}
