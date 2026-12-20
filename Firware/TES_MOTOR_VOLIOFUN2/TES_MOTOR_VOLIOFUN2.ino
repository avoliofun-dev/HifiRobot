
/*
  VOLIOFUN MOTOR TEST V2
  ESP32 DevKit V1 + L298N
  ENA dan ENB dijumper HIGH
*/

#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.println("MAJU");
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  Serial.println("MUNDUR");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.println("BELOK KIRI");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  Serial.println("BELOK KANAN");
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();

  Serial.println("VOLIOFUN MOTOR TEST V2");
  Serial.println("W = MAJU");
  Serial.println("S = MUNDUR");
  Serial.println("A = KIRI");
  Serial.println("D = KANAN");
  Serial.println("X = STOP");
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();

    switch (cmd) {
      case 'W':
      case 'w':
        forward();
        break;

      case 'S':
      case 's':
        backward();
        break;

      case 'A':
      case 'a':
        turnLeft();
        break;

      case 'D':
      case 'd':
        turnRight();
        break;

      case 'X':
      case 'x':
        stopRobot();
        Serial.println("STOP");
        break;
    }
  }
}
