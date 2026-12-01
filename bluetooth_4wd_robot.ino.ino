
#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth Classic is not supported on this board configuration.
#endif

BluetoothSerial SerialBT;

// LEFT BTS7960
#define LEFT_RPWM 25
#define LEFT_LPWM 26
#define LEFT_REN  27
#define LEFT_LEN  14

// RIGHT BTS7960
#define RIGHT_RPWM 32
#define RIGHT_LPWM 33
#define RIGHT_REN  18
#define RIGHT_LEN  19

int motorSpeed = 180;  // Range: 0-255

void setLeftMotor(int speedValue) {
  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {
    analogWrite(LEFT_RPWM, speedValue);
    analogWrite(LEFT_LPWM, 0);
  }
  else if (speedValue < 0) {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, -speedValue);
  }
  else {
    analogWrite(LEFT_RPWM, 0);
    analogWrite(LEFT_LPWM, 0);
  }
}

void setRightMotor(int speedValue) {
  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {
    analogWrite(RIGHT_RPWM, speedValue);
    analogWrite(RIGHT_LPWM, 0);
  }
  else if (speedValue < 0) {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, -speedValue);
  }
  else {
    analogWrite(RIGHT_RPWM, 0);
    analogWrite(RIGHT_LPWM, 0);
  }
}

void stopRobot() {
  setLeftMotor(0);
  setRightMotor(0);
  Serial.println("STOP");
}

void moveForward() {
  setLeftMotor(motorSpeed);
  setRightMotor(motorSpeed);
  Serial.println("FORWARD");
}

void moveBackward() {
  setLeftMotor(-motorSpeed);
  setRightMotor(-motorSpeed);
  Serial.println("BACKWARD");
}

void turnLeft() {
  setLeftMotor(-motorSpeed);
  setRightMotor(motorSpeed);
  Serial.println("LEFT");
}

void turnRight() {
  setLeftMotor(motorSpeed);
  setRightMotor(-motorSpeed);
  Serial.println("RIGHT");
}

void setup() {
  Serial.begin(115200);

  pinMode(LEFT_RPWM, OUTPUT);
  pinMode(LEFT_LPWM, OUTPUT);
  pinMode(LEFT_REN, OUTPUT);
  pinMode(LEFT_LEN, OUTPUT);

  pinMode(RIGHT_RPWM, OUTPUT);
  pinMode(RIGHT_LPWM, OUTPUT);
  pinMode(RIGHT_REN, OUTPUT);
  pinMode(RIGHT_LEN, OUTPUT);

  // Enable both motor drivers
  digitalWrite(LEFT_REN, HIGH);
  digitalWrite(LEFT_LEN, HIGH);
  digitalWrite(RIGHT_REN, HIGH);
  digitalWrite(RIGHT_LEN, HIGH);

  stopRobot();

  // Start Bluetooth Classic
  SerialBT.begin("ESP32_ROBO_CAR");

  Serial.println("Bluetooth Robot Ready!");
  Serial.println("Pair with ESP32_ROBO_CAR");
}

void loop() {

  if (SerialBT.hasClient()) {

    if (SerialBT.available()) {

      char command = SerialBT.read();

      switch (command) {

        case 'F':
        case 'f':
          moveForward();
          break;

        case 'B':
        case 'b':
          moveBackward();
          break;

        case 'L':
        case 'l':
          turnLeft();
          break;

        case 'R':
        case 'r':
          turnRight();
          break;

        case 'S':
        case 's':
          stopRobot();
          break;

        // Speed control: 0 to 9
        case '0':
          motorSpeed = 0;
          stopRobot();
          break;

        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':

          motorSpeed = map(command - '0', 1, 9, 80, 255);

          Serial.print("Speed: ");
          Serial.println(motorSpeed);
          break;
      }
    }

  } else {
    // Stop when Bluetooth disconnects
    stopRobot();
  }

  delay(10);
}
