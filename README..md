# Automatic Plant Watering System

## Introduction
The Automatic Plant Watering System monitors soil moisture and automatically
operates a water pump when the soil becomes dry. An Arduino UNO reads the
analog output of a soil moisture sensor and controls a relay module connected
to a DC water pump.

## Working Principle
1. The soil moisture sensor measures the moisture level in the soil.
2. The Arduino reads the sensor's analog output at pin A0.
3. The program converts the sensor reading into an estimated moisture percentage.
4. If the estimated moisture is below the set threshold, the Arduino activates
   the relay and runs the water pump for a short period.
5. The pump switches off and the system waits for water to soak into the soil.
6. The process repeats to maintain the required moisture level.

## Components
See [Components_List.txt](Components--List.txt).

## Pin Connections (example used in the sketch)

| Component | Arduino UNO |
|---|---|
| Soil moisture sensor AO | A0 |
| Soil moisture sensor VCC | 5V (if supported) |
| Soil moisture sensor GND | GND |
| Relay IN | D7 |
| Relay VCC/GND | As specified by relay module |

Connect the pump through the relay's COM and NO contacts using a separate
power supply suitable for the pump. Do not power the pump from an Arduino pin.

## Arduino Code
Open `Automatic_Plant_Watering_System.ino` in Arduino IDE. Select Arduino UNO
and the correct port, then upload the sketch.

## Calibration
The values `DRY_VALUE` and `WET_VALUE` are examples. Read the sensor value in
dry soil and in thoroughly wet soil using Serial Monitor, then update those
constants. Adjust `WATERING_THRESHOLD` to the desired level. Check whether
your relay is active-low or active-high and set `RELAY_ACTIVE_LOW` accordingly.

## Safety
- Keep the control board and wiring away from water.
- Use a separate correctly rated supply for the pump.
- Check pump voltage/current and relay contact ratings.
- Test the relay and pump with water tubing secured.
- Avoid leaving the pump running unattended during initial testing..

## Project Files
- `Automatic_Plant_Watering_System.ino` – Arduino source code
- `Components_List.txt` – component list
- `Block_Diagram.jpeg` – system block diagram
- `Project_Setup.jpeg` – still frame from the supplied demonstration video
- `README.md` – project description and instructions
- `Automatic_Plant_Watering_Report.pdf` – project report

## Note
The uploaded demonstration video is used as a visual reference. The exact
sensor model, controller board, relay type and pin wiring are not fully
readable in every frame. The sketch therefore uses a common Arduino UNO,
analog soil-moisture sensor and relay-controlled pump arrangement. Verify
the actual wiring and calibrate the sensor before operating the system.
