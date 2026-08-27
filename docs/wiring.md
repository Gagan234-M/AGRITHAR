# AGRITHAR – Pin Connections & Wiring Reference

All pin numbers are taken directly from the firmware source files. Do not modify hardware connections without updating the corresponding `.ino` file.

---

## Subsystem 1 – Bluetooth Rover Control (Arduino UNO #1)

**Source:** `firmware/bluetooth_rover_control/bluetooth_rover_control.ino`

### Arduino UNO #1 ? L298N Motor Driver

| Arduino Pin | L298N Pin | Direction | Note |
|-------------|-----------|-----------|------|
| Pin 5 (PWM) | IN1       | OUTPUT    | Left motor forward |
| Pin 6 (PWM) | IN2       | OUTPUT    | Left motor backward |
| Pin 10 (PWM)| IN3       | OUTPUT    | Right motor forward |
| Pin 11 (PWM)| IN4       | OUTPUT    | Right motor backward |
| GND         | GND       | –         | Common ground |

> **PWM note:** Pins 5, 6, 10, and 11 are hardware PWM-capable on the Arduino UNO. Motor speed is set via `analogWrite()` with a value between 0 and 255.

### Arduino UNO #1 ? HC-05 Bluetooth Module

| Arduino Pin | HC-05 Pin | Note |
|-------------|-----------|------|
| Pin 0 (RX)  | TX        | Hardware Serial |
| Pin 1 (TX)  | RX        | Hardware Serial |
| 5V          | VCC       | 5 V supply |
| GND         | GND       | Common ground |

> Serial baud rate is `9600` in the firmware. Ensure the HC-05 is configured to the same baud rate.

### L298N ? DC Motors

| L298N Terminal | Connected To |
|----------------|--------------|
| OUT1           | Motor 1 (M1) – terminal A |
| OUT2           | Motor 1 (M1) – terminal B |
| OUT3           | Motor 2 (M2) – terminal A |
| OUT4           | Motor 2 (M2) – terminal B |

> Four DC motors are used in a 4-wheel drive configuration. Motors on the same side are wired in parallel to the same L298N output channel pair.

### Onboard LED

| Arduino Pin | Connected To | Note |
|-------------|--------------|------|
| Pin 13      | Onboard LED  | Defined as `LED 13` in firmware |

---

## Subsystem 2 – Soil Moisture & Irrigation (Arduino UNO #2)

**Source:** `firmware/soil_irrigation/soil_irrigation.ino`

| Arduino Pin | Connected To         | Direction | Note |
|-------------|----------------------|-----------|------|
| Pin 3       | Relay module (IN)    | OUTPUT    | `digitalWrite(3, HIGH)` activates relay (pump ON); `LOW` cuts relay (pump OFF) |
| Pin 6       | Soil moisture sensor (DO) | INPUT | `digitalRead(6)` – digital output sensor |
| 5V          | Sensor VCC, Relay VCC | –       | Power supply |
| GND         | Sensor GND, Relay GND | –       | Common ground |

### Relay ? Water Pump

| Relay Terminal | Connected To |
|----------------|--------------|
| NO (Normally Open) | Water pump (+) |
| COM            | Power supply (+) for pump |
| Pump (-)        | Power supply (–) |

### Sensor Logic

The soil moisture sensor used has a **digital output (DO)**. The firmware reads this with `digitalRead()`:

| Sensor Output (Pin 6) | Soil Condition | Relay (Pin 3) | Pump State |
|-----------------------|----------------|---------------|------------|
| HIGH                  | Wet / sufficient moisture | LOW  | OFF |
| LOW                   | Dry / needs water         | HIGH | ON  |

---

## Subsystem 3 – Environmental Monitoring (NodeMCU ESP8266)

**Source:** `firmware/environment_monitoring/environment_monitoring.ino`

| NodeMCU Pin | GPIO | Connected To          | Direction | Note |
|-------------|------|-----------------------|-----------|------|
| D2          | GPIO4 | DHT11 data pin       | INPUT     | `#define DHTpin 4` |
| A0          | ADC  | MQ-series gas sensor (AO) | INPUT | `int sensor = A0` |
| 3.3V        | –    | DHT11 VCC             | –         | DHT11 powered at 3.3 V |
| VIN / 5V    | –    | MQ-series sensor VCC  | –         | MQ sensors typically require 5 V |
| GND         | –    | DHT11 GND, Sensor GND | –         | Common ground |

### DHT11 Wiring

| DHT11 Pin | Connected To |
|-----------|--------------|
| VCC       | NodeMCU 3.3V |
| DATA      | NodeMCU D2 (GPIO4) |
| GND       | NodeMCU GND |

> A 10 kO pull-up resistor between DATA and VCC is recommended for reliable operation.

### MQ-Series Gas Sensor Wiring

| Sensor Pin | Connected To |
|------------|--------------|
| VCC        | 5 V supply   |
| GND        | GND          |
| AO         | NodeMCU A0   |
| DO         | Not connected in this firmware |

> The firmware reads the **analog output (AO)** only. The digital threshold output (DO) is not used. The NodeMCU ESP8266 has a single 10-bit ADC (A0) with an input range of 0–1 V. Ensure the MQ sensor analog output is voltage-divided appropriately to stay within 0–1 V.

### Cloud Variables (Arduino IoT Cloud)

| Variable Name | Cloud Type           | Description |
|---------------|----------------------|-------------|
| `temperature` | `CloudTemperature`   | DHT11 temperature reading (°C) |
| `humidity`    | `CloudRelativeHumidity` | DHT11 relative humidity (%) |
| `airquality`  | `CloudPercentage`    | Raw analog reading from MQ sensor (0–1023 mapped) |
| `message`     | `String`             | Combined status string sent to the dashboard |

---

## Power Supply

| Component | Supply Voltage | Source |
|-----------|---------------|--------|
| Arduino UNO #1 | 5V / 7–12V | Battery pack via voltage regulator |
| Arduino UNO #2 | 5V / 7–12V | Battery pack via voltage regulator |
| NodeMCU ESP8266 | 3.3V / 5V (VIN) | Battery pack via voltage regulator |
| L298N | 5V logic + motor voltage (battery) | Battery pack |
| DC motors | Motor voltage from battery | L298N output channels |
| DC water pump | Rated voltage (check pump specs) | Relay-switched supply |
| Sensors & modules | 3.3V or 5V | Arduino / NodeMCU regulated pins |

> The system uses a 12 V battery pack stepped down to 5 V / 3.3 V via a voltage regulator, as shown in the architecture diagram.
