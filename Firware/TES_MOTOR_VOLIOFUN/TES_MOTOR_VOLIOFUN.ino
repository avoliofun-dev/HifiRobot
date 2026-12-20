
/*
  VOLIOFUN RC V1.0
  ESP32 + PS4 Controller + L298N
  Differential Drive - 2 DC Motors

  Motor kiri  : IN1=25, IN2=26
  Motor kanan : IN3=27, IN4=14
  ENA dan ENB : Jumper terpasang

  Library: Bluepad32
*/

#include <Bluepad32.h>

#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

#define LEFT_INVERT  false
#define RIGHT_INVERT false

#define PWM_FREQ 1000
#define PWM_BITS 8

// Core ESP32 3.x atau 2.x
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #define PWM_BEGIN(pin, ch) ledcAttach(pin, PWM_FREQ, PWM_BITS)
  #define PWM_WRITE(pin, ch, duty) ledcWrite(pin, duty)
#else
  #define PWM_BEGIN(pin, ch) do { \
    ledcSetup(ch, PWM_FREQ, PWM_BITS); \
    ledcAttachPin(pin, ch); \
  } while(0)
  #define PWM_WRITE(pin, ch, duty) ledcWrite(ch, duty)
#endif

#define DEADZONE 40
#define MAX_PWM 200

ControllerPtr myController = nullptr;

int currentLeft = 0;
int currentRight = 0;

unsigned long lastPrint = 0;

// =================================
// MOTOR CONTROL
// =================================

void setMotor(bool left, int dir, int duty) {

  if (left ? LEFT_INVERT : RIGHT_INVERT)
    dir = -dir;

  int a = left ? IN1 : IN3;
  int b = left ? IN2 : IN4;

  int ca = left ? 0 : 2;
  int cb = left ? 1 : 3;

  duty = constrain(duty, 0, 255);

  PWM_WRITE(a, ca, dir > 0 ? duty : 0);
  PWM_WRITE(b, cb, dir < 0 ? duty : 0);
}

void stopAll() {
  setMotor(true, 0, 0);
  setMotor(false, 0, 0);

  currentLeft = 0;
  currentRight = 0;
}

void driveMotor(int left, int right) {

  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  setMotor(true,
           left > 0 ? 1 : left < 0 ? -1 : 0,
           abs(left));

  setMotor(false,
           right > 0 ? 1 : right < 0 ? -1 : 0,
           abs(right));

  currentLeft = left;
  currentRight = right;
}

// =================================
// CONTROLLER CONNECTION
// =================================

void onConnectedController(ControllerPtr ctl) {

  if (myController == nullptr) {
    myController = ctl;

    Serial.println();
    Serial.println("================================");
    Serial.println("PS4 CONTROLLER TERHUBUNG!");
    Serial.println("VOLIOFUN SIAP DIKENDALIKAN");
    Serial.println("================================");

  } else {
    Serial.println("Controller tambahan ditolak.");
  }
}

void onDisconnectedController(ControllerPtr ctl) {

  if (myController == ctl) {
    myController = nullptr;

    stopAll();

    Serial.println("PS4 TERPUTUS!");
    Serial.println("MOTOR STOP - FAILSAFE AKTIF");
  }
}

// =================================
// PS4 ANALOG CONTROL
// =================================

void controlRobot(ControllerPtr ctl) {

  // Analog kiri:
  // Y negatif = maju
  // Y positif = mundur
  // X negatif = kiri
  // X positif = kanan

  int throttle = -ctl->axisY();
  int steering = ctl->axisX();

  // Deadzone
  if (abs(throttle) < DEADZONE)
    throttle = 0;

  if (abs(steering) < DEADZONE)
    steering = 0;

  // Differential drive mixing
  int left = throttle + steering;
  int right = throttle - steering;

  // Normalisasi agar tidak melewati batas
  int maxVal = max(abs(left), abs(right));

  if (maxVal > 512) {
    left = left * 512 / maxVal;
    right = right * 512 / maxVal;
  }

  // Konversi analog menjadi PWM
  left = map(left, -512, 512, -MAX_PWM, MAX_PWM);
  right = map(right, -512, 512, -MAX_PWM, MAX_PWM);

  driveMotor(left, right);

  // Monitoring
  if (millis() - lastPrint >= 250) {

    lastPrint = millis();

    Serial.printf(
      "THROTTLE:%4d | STEERING:%4d | LEFT:%4d | RIGHT:%4d\n",
      throttle, steering, left, right
    );
  }
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  const int pins[] = {IN1, IN2, IN3, IN4};

  for (int i = 0; i < 4; i++) {
    pinMode(pins[i], OUTPUT);
    PWM_BEGIN(pins[i], i);
  }

  stopAll();

  Serial.println();
  Serial.println("================================");
  Serial.println("       VOLIOFUN RC V1.0");
  Serial.println("================================");

  BP32.setup(
    &onConnectedController,
    &onDisconnectedController
  );

  BP32.enableNewBluetoothConnections(true);

  Serial.println("Bluetooth PS4 READY");
  Serial.println("Silakan hubungkan stik PS4.");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  BP32.update();

  if (myController &&
      myController->isConnected() &&
      myController->hasData()) {

    controlRobot(myController);

  } else {

    stopAll();
  }

  delay(10);
}
