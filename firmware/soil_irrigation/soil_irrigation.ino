/*
  AGRITHAR - Soil Moisture & Irrigation Subsystem
  Arduino UNO #2

  Pin Connections:
    Pin 3 (OUTPUT) -> Relay module (controls DC water pump)
    Pin 6 (INPUT)  -> Soil moisture sensor (digital output)

  Logic:
    Soil sensor HIGH -> soil is wet  -> relay OFF (pump stops)
    Soil sensor LOW  -> soil is dry  -> relay ON  (pump runs)
*/

int water; // stores the digital reading from the soil sensor

void setup() {
  pinMode(3, OUTPUT); // output pin for relay board - sends signal to the relay
  pinMode(6, INPUT);  // input pin from soil moisture sensor
}

void loop() {
  water = digitalRead(6); // read digital signal from the soil sensor

  if (water == HIGH) {     // soil is wet - stop the pump
    digitalWrite(3, LOW);  // LOW cuts the relay (pump OFF)
  } else {                 // soil is dry - run the pump
    digitalWrite(3, HIGH); // HIGH activates the relay (pump ON)
  }

  delay(400);
}
