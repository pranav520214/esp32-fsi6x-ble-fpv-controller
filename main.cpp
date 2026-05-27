#include <Arduino.h>
#include <BleGamepad.h>

BleGamepad bleGamepad("FS-i6X FPV Controller", "ESP32", 100);

// PPM input pin from FS-i6X trainer port
constexpr uint8_t PPM_PIN = 4;

// FS-i6X channel settings
constexpr int PPM_MIN = 1000;
constexpr int PPM_MID = 1500;
constexpr int PPM_MAX = 2000;

constexpr int CHANNELS = 8;
constexpr uint16_t SYNC_GAP_US = 3000;
constexpr uint16_t VALID_MIN_US = 750;
constexpr uint16_t VALID_MAX_US = 2250;

// Channel order for most FS-i6X radios:
// CH1 = Roll
// CH2 = Pitch
// CH3 = Throttle
// CH4 = Yaw
constexpr uint8_t CH_ROLL     = 0;
constexpr uint8_t CH_PITCH    = 1;
constexpr uint8_t CH_THROTTLE = 2;
constexpr uint8_t CH_YAW      = 3;

volatile uint16_t ppm[CHANNELS];
volatile uint8_t ppmIndex = 0;
volatile uint32_t lastRise = 0;
volatile bool frameReady = false;
volatile uint32_t lastFrameTime = 0;

uint16_t ch[CHANNELS];

void IRAM_ATTR ppmISR() {
  uint32_t now = micros();
  uint32_t width = now - lastRise;
  lastRise = now;

  if (width > SYNC_GAP_US) {
    if (ppmIndex >= 4) {
      frameReady = true;
      lastFrameTime = millis();
    }
    ppmIndex = 0;
  } else {
    if (ppmIndex < CHANNELS && width >= VALID_MIN_US && width <= VALID_MAX_US) {
      ppm[ppmIndex++] = (uint16_t)width;
    }
  }
}

// BLE Gamepad library default axis range is 0 to 32767.
// Center is around 16384.
int axisCentered(uint16_t us, bool invert = false) {
  us = constrain(us, PPM_MIN, PPM_MAX);

  int value = map(us, PPM_MIN, PPM_MAX, 0, 32767);

  // Small deadband near center
  if (abs(value - 16384) < 600) {
    value = 16384;
  }

  if (invert) {
    value = 32767 - value;
  }

  return constrain(value, 0, 32767);
}

int axisThrottle(uint16_t us, bool invert = false) {
  us = constrain(us, PPM_MIN, PPM_MAX);

  int value = map(us, PPM_MIN, PPM_MAX, 0, 32767);

  if (invert) {
    value = 32767 - value;
  }

  return constrain(value, 0, 32767);
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < CHANNELS; i++) {
    ch[i] = PPM_MID;
    ppm[i] = PPM_MID;
  }

  ch[CH_THROTTLE] = PPM_MIN;
  ppm[CH_THROTTLE] = PPM_MIN;

  pinMode(PPM_PIN, INPUT);

  bleGamepad.begin();

  attachInterrupt(digitalPinToInterrupt(PPM_PIN), ppmISR, RISING);

  Serial.println("FS-i6X Bluetooth FPV controller started.");
  Serial.println("Pair with: FS-i6X FPV Controller");
}

void loop() {
  bool gotFrame = false;
  uint32_t age = 0;

  noInterrupts();
  gotFrame = frameReady;
  age = millis() - lastFrameTime;

  if (gotFrame) {
    for (int i = 0; i < CHANNELS; i++) {
      ch[i] = ppm[i];
    }
    frameReady = false;
  }
  interrupts();

  if (!bleGamepad.isConnected()) {
    delay(20);
    return;
  }

  // Failsafe: no PPM signal
  if (age > 250) {
    bleGamepad.setAxes(
      16384,  // X roll center
      16384,  // Y pitch center
      16384,  // Z yaw center
      0,      // RX throttle low
      0,
      0,
      0,
      0
    );
    delay(10);
    return;
  }

  int roll     = axisCentered(ch[CH_ROLL], false);
  int pitch    = axisCentered(ch[CH_PITCH], true);
  int yaw      = axisCentered(ch[CH_YAW], false);
  int throttle = axisThrottle(ch[CH_THROTTLE], false);

  // Axis order:
  // X, Y, Z, RX, RY, RZ, Slider1, Slider2
  bleGamepad.setAxes(
    roll,
    pitch,
    yaw,
    throttle,
    0,
    0,
    0,
    0
  );

  delay(8);
}
