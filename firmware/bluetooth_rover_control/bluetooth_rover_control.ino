/*
Code Name: Arduino Bluetooth Control Car
Code URI: https://circuitbest.com/category/arduino-projects/
Author: Make DIY
Author URI: https://circuitbest.com/author/admin/
Description: This program is used to control a robot using an app
that communicates with Arduino through a Bluetooth module.
App URI: https://bit.ly/2BlMAea
Version: 1.0
License: Remixing or Changing this Thing is allowed. Commercial use is not allowed.

Adapted for AGRITHAR Bluetooth Rover Subsystem (Arduino UNO #1)

Pin Connections:
  Pin  5 (in1) -> L298N IN1
  Pin  6 (in2) -> L298N IN2
  Pin 10 (in3) -> L298N IN3
  Pin 11 (in4) -> L298N IN4
  Pin 13       -> Onboard LED
  Pin  0 (RX)  -> HC-05 TX
  Pin  1 (TX)  -> HC-05 RX  (hardware Serial at 9600 baud)

Command map:
  F  -> Forward         B  -> Backward
  L  -> Left            R  -> Right
  G  -> Forward-left    I  -> Forward-right
  H  -> Back-left       J  -> Back-right
  S  -> Stop (with electronic brake)
  0  -> Speed 100       1  -> Speed 140
  2  -> Speed 153       3  -> Speed 165
  4  -> Speed 178       5  -> Speed 191
  6  -> Speed 204 (default)
  7  -> Speed 216       8  -> Speed 229
  9  -> Speed 242       q  -> Speed 255
*/

#define in1 5  // L298N Motor Driver pins
#define in2 6
#define in3 10
#define in4 11
#define LED 13

int command;         // stores the command received from the Bluetooth app
int Speed = 204;     // PWM speed value (0-255); default is 204 (~80%)
int Speedsec;
int buttonState = 0;
int lastButtonState = 0;
int Turnradius = 0;  // differential speed for turns (0-255); must be <= Speed
int brakeTime = 45;
int brkonoff = 1;    // 1 = electronic braking enabled, 0 = disabled

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600); // baud rate must match HC-05 configuration
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();
    Stop(); // stop motors before executing new command
    switch (command) {
      case 'F': forward();      break;
      case 'B': back();         break;
      case 'L': left();         break;
      case 'R': right();        break;
      case 'G': forwardleft();  break;
      case 'I': forwardright(); break;
      case 'H': backleft();     break;
      case 'J': backright();    break;
      case '0': Speed = 100;    break;
      case '1': Speed = 140;    break;
      case '2': Speed = 153;    break;
      case '3': Speed = 165;    break;
      case '4': Speed = 178;    break;
      case '5': Speed = 191;    break;
      case '6': Speed = 204;    break;
      case '7': Speed = 216;    break;
      case '8': Speed = 229;    break;
      case '9': Speed = 242;    break;
      case 'q': Speed = 255;    break;
    }
    Speedsec = Turnradius;
    if (brkonoff == 1) {
      brakeOn();
    } else {
      brakeOff();
    }
  }
}

void forward() {
  analogWrite(in1, Speed);
  analogWrite(in3, Speed);
}

void back() {
  analogWrite(in2, Speed);
  analogWrite(in4, Speed);
}

void left() {
  analogWrite(in3, Speed);
  analogWrite(in2, Speed);
}

void right() {
  analogWrite(in4, Speed);
  analogWrite(in1, Speed);
}

void forwardleft() {
  analogWrite(in1, Speedsec);
  analogWrite(in3, Speed);
}

void forwardright() {
  analogWrite(in1, Speed);
  analogWrite(in3, Speedsec);
}

void backright() {
  analogWrite(in2, Speed);
  analogWrite(in4, Speedsec);
}

void backleft() {
  analogWrite(in2, Speedsec);
  analogWrite(in4, Speed);
}

void Stop() {
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  analogWrite(in3, 0);
  analogWrite(in4, 0);
}

void brakeOn() {
  // Electronic braking: briefly drives motors against motion when Stop command is received
  buttonState = command;
  if (buttonState != lastButtonState) {
    if (buttonState == 'S') {
      if (lastButtonState != buttonState) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, HIGH);
        digitalWrite(in3, HIGH);
        digitalWrite(in4, HIGH);
        delay(brakeTime);
        Stop();
      }
    }
    lastButtonState = buttonState;
  }
}

void brakeOff() {
  // No electronic braking; motors coast to a stop
}
