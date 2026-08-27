# AGRITHAR

A Bluetooth-controlled agricultural rover prototype that combines mobile-controlled movement, soil-moisture-triggered irrigation, and IoT-based environmental monitoring via Arduino IoT Cloud.

---

## Project Overview

AGRITHAR is a student-built prototype developed to demonstrate how basic IoT and embedded systems techniques can be applied to agricultural field assistance. The rover is manually driven over a field using a Bluetooth mobile application. A separate soil-moisture-sensing subsystem independently controls a water pump based on soil condition. A third subsystem (NodeMCU ESP8266) reads temperature, humidity, and a gas sensor value, then streams this data to an Arduino IoT Cloud dashboard.

The project was presented at **Technisium 2026**, a national-level technical symposium at Siddaganga Institute of Technology.

---

## System Architecture

![AGRITHAR System Architecture](docs/architecture.png)

The system is divided into three independent subsystems:

### 1. Rover Movement Subsystem (Arduino UNO #1)
```
Mobile App (Bluetooth)
       |
    HC-05
       |
 Arduino UNO #1
       |
    L298N Motor Driver
       |
  4 x DC Motors (4WD chassis)
```
The user sends directional and speed commands via a Bluetooth app. The HC-05 module receives the serial data and passes it to Arduino UNO #1, which uses `analogWrite()` over PWM pins to control the L298N motor driver and drive the four wheels.

### 2. Soil Moisture & Irrigation Subsystem (Arduino UNO #2)
```
Soil Moisture Sensor (digital output)
       |
 Arduino UNO #2
       |
   Relay Module
       |
  DC Water Pump
       |
  Water Source
```
Arduino UNO #2 reads the digital output of the soil moisture sensor. If the sensor reads LOW (soil is dry), the relay is activated and the pump runs. If it reads HIGH (soil is wet), the relay is cut and the pump stops.

### 3. Environmental Monitoring Subsystem (NodeMCU ESP8266)
```
DHT11 (Temp + Humidity)  MQ-series Sensor (Gas/Air Quality)
           \                     /
            \                   /
           NodeMCU ESP8266
                  |
               Wi-Fi
                  |
         Arduino IoT Cloud
                  |
           Cloud Dashboard
```
The NodeMCU reads temperature and humidity from a DHT11 sensor and an analog gas reading from an MQ-series sensor. These values are pushed to four cloud variables (`temperature`, `humidity`, `airquality`, `message`) and displayed on the Arduino IoT Cloud dashboard.

---

## Working Principle

### Rover Movement

1. The user opens the Bluetooth control app on their mobile device and pairs with the HC-05 module.
2. Directional buttons in the app send single-character commands over Bluetooth serial at 9600 baud.
3. The HC-05 passes the character to Arduino UNO #1 via hardware Serial (pins 0/1).
4. The Arduino reads the command in `loop()`, stops the motors, then calls the appropriate movement function.
5. PWM values written to pins 5, 6, 10, and 11 control the L298N IN1–IN4 inputs, determining motor direction and speed.

**Supported commands:**

| Command | Action          | Command | Action           |
|---------|-----------------|---------|------------------|
| `F`     | Forward         | `B`     | Backward         |
| `L`     | Left            | `R`     | Right            |
| `G`     | Forward-left    | `I`     | Forward-right    |
| `H`     | Back-left       | `J`     | Back-right       |
| `S`     | Stop (brake)    |         |                  |
| `0`–`9` | Speed 100–242   | `q`     | Speed 255 (max)  |

The default speed is 204 (~80% PWM). Speed steps 0–9 and `q` adjust the PWM value from 100 to 255.

An optional electronic braking routine (`brakeOn`) briefly short-drives all motor pins HIGH for `brakeTime` milliseconds when a Stop command is received, then cuts power.

### Soil Irrigation

1. Arduino UNO #2 reads the **digital output** of the soil moisture sensor on Pin 6 every 400 ms.
2. If the reading is **LOW** (soil is dry), Pin 3 is set HIGH, which activates the relay module and switches the DC water pump ON.
3. If the reading is **HIGH** (sufficient moisture), Pin 3 is set LOW, cutting the relay and turning the pump OFF.
4. No threshold calibration is done in software; the sensor's built-in comparator sets the digital threshold.

### Environmental Monitoring

1. On startup, the NodeMCU connects to Wi-Fi using credentials from `arduino_secrets.h` and registers with Arduino IoT Cloud.
2. In each `loop()` iteration, `ArduinoCloud.update()` is called first to maintain the cloud connection.
3. The DHT11 is read via the DHT library (humidity and temperature). Values are assigned to the `humidity` and `temperature` cloud variables.
4. The MQ-series sensor analog output is read from A0. The raw 10-bit value (0–1023) is assigned to the `airquality` cloud variable (type `CloudPercentage`).
5. A combined status string is built and assigned to the `message` cloud variable.
6. All four variables are visible and updated in real time on the Arduino IoT Cloud dashboard.

**Cloud variables:**

| Variable      | Type                    | Source              |
|---------------|-------------------------|---------------------|
| `temperature` | `CloudTemperature`      | DHT11               |
| `humidity`    | `CloudRelativeHumidity` | DHT11               |
| `airquality`  | `CloudPercentage`       | MQ-series sensor A0 |
| `message`     | `String`                | Combined status     |

---

## Hardware

| Component             | Qty | Purpose                                  |
|-----------------------|-----|------------------------------------------|
| Arduino UNO           | 2   | Rover movement control; irrigation control |
| NodeMCU ESP8266       | 1   | Environmental monitoring and cloud connectivity |
| HC-05 Bluetooth module| 1   | Wireless command reception from mobile app |
| L298N motor driver    | 1   | Drives DC motors from Arduino PWM signals |
| DC motors             | 4   | 4-wheel drive rover movement             |
| DHT11                 | 1   | Temperature and relative humidity sensing |
| MQ-series gas sensor  | 1   | Relative gas / air-quality analog reading |
| Soil moisture sensor  | 1   | Digital soil condition detection         |
| Relay module          | 1   | Switches the water pump circuit          |
| DC water pump         | 1   | Irrigation water delivery                |
| 12 V battery pack     | 1   | Main power supply                        |
| Voltage regulator     | 1   | Steps down 12 V to 5 V / 3.3 V          |

---

## Pin Connections

For full wiring details refer to [`docs/wiring.md`](docs/wiring.md).

**Quick reference:**

| Subsystem | Signal | Arduino/NodeMCU Pin | Connected To |
|-----------|--------|---------------------|--------------|
| Rover     | IN1    | Pin 5 (PWM)         | L298N IN1 |
| Rover     | IN2    | Pin 6 (PWM)         | L298N IN2 |
| Rover     | IN3    | Pin 10 (PWM)        | L298N IN3 |
| Rover     | IN4    | Pin 11 (PWM)        | L298N IN4 |
| Rover     | Serial | Pin 0/1 (HW Serial) | HC-05 TX/RX |
| Irrigation| Relay  | Pin 3 (OUTPUT)      | Relay IN |
| Irrigation| Sensor | Pin 6 (INPUT)       | Soil sensor DO |
| Env. Mon. | DHT11  | D2 / GPIO4          | DHT11 DATA |
| Env. Mon. | Gas    | A0                  | MQ sensor AO |

---

## Software & Libraries

| Tool / Library | Purpose |
|----------------|---------|
| Arduino IDE    | Firmware development and upload |
| Arduino C/C++  | Programming language for all three subsystems |
| ESP8266 board support (ESP8266 Community) | NodeMCU board support in Arduino IDE |
| DHT sensor library (Adafruit) | Reading DHT11 temperature and humidity |
| ArduinoIoTCloud library | Arduino IoT Cloud connectivity |
| Arduino_ConnectionHandler | Wi-Fi connection management for IoT Cloud |

---

## Repository Structure

```
AGRITHAR/
|
+-- README.md
|
+-- firmware/
|   +-- bluetooth_rover_control/
|   |   +-- bluetooth_rover_control.ino
|   |
|   +-- soil_irrigation/
|   |   +-- soil_irrigation.ino
|   |
|   +-- environment_monitoring/
|       +-- environment_monitoring.ino
|       +-- thingProperties.h
|       +-- arduino_secrets.example.h
|
+-- docs/
|   +-- architecture.png
|   +-- wiring.md
|
+-- .gitignore
```

---

## Setup & Running

### Rover Firmware (Arduino UNO #1)

1. Wire the HC-05, L298N, and motors as described in [`docs/wiring.md`](docs/wiring.md).
2. Open `firmware/bluetooth_rover_control/bluetooth_rover_control.ino` in Arduino IDE.
3. Select **Board: Arduino UNO** and the correct COM port.
4. Upload the sketch.
5. Pair your phone with the HC-05 (default PIN: `1234` or `0000`).
6. Open a Bluetooth serial terminal or the compatible app (see `App URI` in the sketch header).
7. Send movement commands (`F`, `B`, `L`, `R`, `S`, etc.) and speed commands (`0`–`9`, `q`).

### Irrigation Firmware (Arduino UNO #2)

1. Connect the soil moisture sensor DO pin to Arduino Pin 6 and the relay IN pin to Arduino Pin 3.
2. Wire the relay to the water pump and power supply as described in [`docs/wiring.md`](docs/wiring.md).
3. Open `firmware/soil_irrigation/soil_irrigation.ino` in Arduino IDE.
4. Select **Board: Arduino UNO** and the correct COM port.
5. Upload the sketch.
6. Test by inserting the sensor into dry soil (pump should activate) and wet soil (pump should stop).

### Environmental Monitoring Firmware (NodeMCU ESP8266)

1. Create an Arduino IoT Cloud account and set up a Thing with the four variables listed in the [Cloud Variables](#cloud-variables) table above.
2. Copy `arduino_secrets.example.h` to `arduino_secrets.h` in the same folder.
3. Fill in your Wi-Fi SSID, password, device ID, and device secret key in `arduino_secrets.h`.
4. Install the required libraries via Arduino IDE Library Manager:
   - **DHT sensor library** by Adafruit
   - **ArduinoIoTCloud**
   - **Arduino_ConnectionHandler**
5. Install ESP8266 board support: go to *File > Preferences*, add `http://arduino.esp8266.com/stable/package_esp8266com_index.json` to Additional Boards Manager URLs, then install **esp8266 by ESP8266 Community** from *Tools > Board > Boards Manager*.
6. Select **Board: NodeMCU 1.0 (ESP-12E Module)** and the correct COM port.
7. Upload the sketch.
8. Open the Arduino IoT Cloud dashboard to view live sensor data.

---

## Security

**Do not commit `arduino_secrets.h` to version control.** This file contains your Wi-Fi password and Arduino IoT Cloud device key.

- `arduino_secrets.h` is listed in `.gitignore` and will not be tracked by Git.
- Use `arduino_secrets.example.h` as a template. It contains only placeholder values and is safe to commit.
- Never share your device secret key or Wi-Fi credentials publicly.

---

## Limitations

- Rover movement is entirely manual; there is no obstacle detection or autonomous navigation in the current firmware.
- The DHT11 sensor has a typical accuracy of ±2°C and ±5% RH, which limits precision in field measurements.
- The MQ-series sensor provides a relative analog reading. It is not calibrated against a reference standard and does not produce a certified AQI measurement.
- The soil moisture sensor uses a fixed digital threshold set by an onboard comparator potentiometer; no adaptive calibration is implemented in software.
- The three subsystems operate independently; there is no inter-device communication between the two Arduino UNOs and the NodeMCU.
- The prototype has been tested in controlled conditions and has not undergone extended field testing for weather resistance or durability.

---

## Future Scope

The following are potential improvements for future versions of the project. None of these features exist in the current prototype.

- GPS-based position tracking for field mapping
- Ultrasonic or IR obstacle detection for semi-autonomous movement
- Camera module for visual crop monitoring
- Calibrated gas sensor with AQI conversion
- Analog soil moisture threshold adjustable via software
- Inter-device communication (e.g., I2C or UART link between subsystems)
- Solar charging integration
- Weather-resistant enclosure for field deployment
- LoRa communication for longer range
- Improved mobile dashboard (Flutter / React Native app)

---

## Attribution

The Bluetooth rover control firmware is based on the **Arduino Bluetooth Control Car** example by **Make DIY / CircuitBest**.

- Code URI: https://circuitbest.com/category/arduino-projects/
- Author URI: https://circuitbest.com/author/admin/
- License: Remixing or Changing this Thing is allowed. Commercial use is not allowed.

---

## Acknowledgements

Developed as a student project at **Siddaganga Institute of Technology** and presented at Technisium 2026, a national-level technical symposium.
