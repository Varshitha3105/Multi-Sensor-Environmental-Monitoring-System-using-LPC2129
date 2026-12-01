Multi-Sensor Environmental Monitoring System using LPC2129

Project Overview

The system monitors different environmental parameters such as temperature, light intensity, soil moisture, and water presence using multiple sensors.
The sensor readings are processed by the LPC2129 microcontroller and displayed on a 16×2 LCD and a PC/Laptop through UART communication.
The system also uses three LEDs (Green, Yellow, and Red) to indicate different environmental conditions and alert levels.

Objectives

- Monitor environmental temperature using the LM35 sensor.
- Measure surrounding light intensity using an LDR sensor.
- Monitor soil moisture using a soil moisture sensor.
- Detect water presence using a digital water sensor.
- Display sensor readings and system status on an LCD.
- Transmit sensor information to a PC/Laptop using UART.
- Provide visual alerts using LED indicators.

 Hardware Components

| Component | Purpose |
|---|---|
| LPC2129 (ARM7) | Main microcontroller |
| LM35 Temperature Sensor | Temperature monitoring |
| LDR Sensor | Light intensity detection |
| Soil Moisture Sensor | Soil moisture monitoring |
| Water Sensor | Water presence detection |
| 16×2 LCD | Displaying sensor readings |
| Green LED | Normal condition |
| Yellow LED | Warning condition |
| Red LED | Alert condition |
| 5V Power Supply | Power supply |

 Pin Configuration

| Sensor / Component | LPC2129 Pin |
|---|---|
| LM35 Temperature Sensor | ADC Channel 1 |
| LDR Sensor | ADC Channel 2 |
| Soil Moisture Sensor | ADC Channel 3 |
| Water Sensor | P0.5 |
| Green LED | P0.17 |
| Yellow LED | P0.18 |
| Red LED | P0.19 |

 Working Principle

1. The LM35, LDR, and Soil Moisture sensors provide analog outputs to the LPC2129 microcontroller.
2. The ADC converts these analog signals into digital values.
3. The water sensor provides a digital signal to the microcontroller through GPIO.
4. The microcontroller processes the sensor readings and determines the environmental conditions.
5. The results are displayed on the 16×2 LCD.
6. UART communication is used to transmit the sensor readings to a PC/Laptop terminal.
7. LEDs indicate the overall system condition.

UART Output
Example output displayed on the PC/Laptop terminal:

Multi-Sensor Environmental Monitoring
System using LPC2129
-----------------------------------------
Temperature    : 30.5 °C
Light Level    : NORMAL
Soil Moisture  : 72 %
Water Sensor   : NOT DETECTED
System Status  : SAFE
LED Status     : GREEN
-----------------------------------------

Key Features

- Real-time environmental monitoring.
- Multiple sensor interfacing with LPC2129.
- Analog-to-Digital Conversion (ADC).
- Digital GPIO interfacing.
- UART-based serial communication.
- LCD-based monitoring.
- LED-based status indication.

Applications

- Smart agriculture and irrigation monitoring.
- Greenhouse monitoring systems.
- Environmental monitoring.
- Water leakage detection.
- Smart home automation.
