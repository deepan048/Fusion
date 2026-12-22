# 🚦 SMART TRAFFIC SIGNAL AND CONGESTION MANAGEMENT SYSTEM

### Team: INNOV8

An intelligent traffic management system using an **ESP32 microcontroller and four IR sensors** to detect vehicle density in four different lanes and automatically control traffic signals based on congestion levels.

---

## 📌 Project Overview

Traditional traffic signals operate using fixed time intervals, regardless of the number of vehicles waiting in each lane. This can lead to unnecessary waiting time and traffic congestion.

Our **Smart Traffic Signal and Congestion Management System** aims to improve traffic flow by detecting the number of vehicles in each lane and automatically allocating green signal time according to traffic density.

The system uses four IR sensors connected to an ESP32 controller to monitor four lanes. The lane with the highest detected vehicle count receives the highest priority.

---

## 🎯 Objectives

- Detect vehicles in four different traffic lanes.
- Monitor vehicle density using IR sensors.
- Identify the lane with the highest traffic congestion.
- Automatically assign priority based on vehicle count.
- Calculate green signal duration according to traffic density.
- Reduce unnecessary waiting time at traffic signals.
- Demonstrate an intelligent and automated traffic control system.

---

## 🛠️ Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| IR Sensors | 4 |
| Red LEDs | 4 |
| Yellow LEDs | 4 |
| Green LEDs | 4 |
| Resistors | As required |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |
| Power Supply | 1 |

---

## ⚙️ Technologies Used

- **Microcontroller:** ESP32
- **Programming Language:** Embedded C / Arduino C++
- **Development Environment:** Arduino IDE
- **Vehicle Detection:** IR Sensors
- **Communication:** Serial Monitor
- **Control System:** Automated Traffic Signal Management

---

## 🔌 Pin Configuration

### 1. IR Sensor Connections

| Lane | ESP32 GPIO Pin |
|---|---:|
| Lane 1 | GPIO 4 |
| Lane 2 | GPIO 16 |
| Lane 3 | GPIO 17 |
| Lane 4 | GPIO 18 |

### 2. Traffic Signal LED Connections

| Lane | Red LED | Yellow LED | Green LED |
|---|---:|---:|---:|
| Lane 1 | 13 | 12 | 14 |
| Lane 2 | 27 | 26 | 25 |
| Lane 3 | 33 | 32 | 23 |
| Lane 4 | 22 | 21 | 19 |

---

## 🔄 Working Principle

The system operates through the following steps:

**Step 1: Vehicle Detection**

Four IR sensors continuously monitor the vehicles in their respective lanes.

**Step 2: Vehicle Counting**

Whenever a vehicle is detected, the ESP32 increments the vehicle count of that particular lane.

**Step 3: Traffic Density Analysis**

After the detection period of 10 seconds, the controller compares the vehicle counts of all four lanes.

**Step 4: Priority Assignment**

The lanes are arranged in descending order based on the number of detected vehicles. The lane with the highest vehicle count receives the highest priority.

**Step 5: Green Signal Allocation**

The system calculates the green signal duration based on the vehicle count.

- Each detected vehicle is allocated 2 seconds.
- Maximum green signal duration is 30 seconds.
- Lanes without detected vehicles are skipped.

**Step 6: Signal Transition**

After the green signal period, the yellow signal is activated for 1 second. Then, all lanes return to red before the next lane is activated.

**Step 7: Repeat Cycle**

After completing the traffic cycle, the system starts a new vehicle detection cycle.

---

## 🧠 Algorithm

1. Initialize the ESP32 and configure all sensor and LED pins.
2. Set all traffic signals to red.
3. Start vehicle detection for 10 seconds.
4. Count the vehicles detected in each lane.
5. Sort the four lanes based on vehicle count.
6. Select the lane with the highest priority.
7. Check whether the selected lane has vehicles.
8. If the lane is empty, skip it.
9. If vehicles are present, calculate the green signal duration.
10. Activate the green signal for the selected lane.
11. Activate the yellow signal for 1 second.
12. Turn all signals red.
13. Repeat the process for the remaining lanes.
14. Start the next traffic detection cycle.

---

## ⏱️ Time Configuration

| Parameter | Duration |
|---|---:|
| Vehicle Detection Time | 10 seconds |
| Time Per Vehicle | 2 seconds |
| Maximum Green Signal Time | 30 seconds |
| Debounce Time | 300 milliseconds |
| Yellow Signal Time | 1 second |
| Delay Between Lanes | 500 milliseconds |

---

## 📊 Priority Calculation

The system uses the number of detected vehicles to determine lane priority.

**Example:**

| Lane | Vehicle Count | Priority |
|---|---:|---|
| Lane 1 | 3 | 3 |
| Lane 2 | 8 | 1 |
| Lane 3 | 5 | 2 |
| Lane 4 | 1 | 4 |

In this example, Lane 2 receives the first green signal because it has the highest vehicle count.

### Green Signal Formula

Green signal duration is calculated using:

`Green Time = Number of Vehicles × 2 seconds`

The maximum green signal duration is limited to 30 seconds.

**Example:**

If a lane has 8 vehicles:

Green Time = 8 × 2 = 16 seconds.

Therefore, the lane receives a green signal for 16 seconds.

---

## 💻 Software Implementation

The program is developed using Arduino-compatible C++ for the ESP32.

The main functions used in the program are:

| Function | Purpose |
|---|---|
| `setup()` | Initializes the ESP32 and pins |
| `loop()` | Runs the main traffic management cycle |
| `allRed()` | Turns all traffic signals red |
| `detectVehicles()` | Detects and counts vehicles |
| `sortPriority()` | Sorts lanes based on vehicle count |
| `calculateGreenTime()` | Calculates green signal duration |
| `giveSignal()` | Controls the selected lane's traffic signal |

---

## 🚀 How to Run the Project

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Connect the IR sensors and LEDs according to the pin configuration.
4. Connect the ESP32 to the computer using a USB cable.
5. Open the project source code (`.ino`) in Arduino IDE.
6. Select the appropriate ESP32 board.
7. Select the correct COM port.
8. Compile and upload the program.
9. Open the Serial Monitor.
10. Set the baud rate to **115200**.
11. Observe vehicle detection, lane priority and traffic signal operation.

---

## 📟 Expected Serial Monitor Output

```text
SMART TRAFFIC MANAGEMENT SYSTEM
ESP32 Initialized Successfully

Vehicle detection started...

Lane 1 Vehicle Count: 3
Lane 2 Vehicle Count: 8
Lane 3 Vehicle Count: 5
Lane 4 Vehicle Count: 1

Detection completed.

--- TRAFFIC REPORT ---

Lane 2 : 8 vehicles
Lane 3 : 5 vehicles
Lane 1 : 3 vehicles
Lane 4 : 1 vehicles

Lane 2 gets GREEN signal.
Vehicles: 8
Green Duration: 16 seconds

Lane 3 gets GREEN signal.
Vehicles: 5
Green Duration: 10 seconds

Lane 1 gets GREEN signal.
Vehicles: 3
Green Duration: 6 seconds

Lane 4 gets GREEN signal.
Vehicles: 1
Green Duration: 2 seconds

Traffic cycle completed.
Starting next detection cycle...
```

*Note: The output above is an illustrative example. Actual values depend on sensor detection.*

---

## ⭐ Key Features

- Four-lane traffic monitoring.
- Automatic vehicle counting.
- Dynamic lane priority selection.
- Congestion-based green signal allocation.
- Automatic red, yellow and green signal control.
- Empty lane skipping.
- Maximum green signal time limitation.
- Continuous traffic monitoring.

---

## 🔮 Future Enhancements

- Integration of IoT technology for remote traffic monitoring.
- Real-time traffic monitoring through a mobile application.
- Emergency vehicle detection and priority management.
- Integration of cameras for advanced vehicle detection.
- Cloud-based traffic data storage and analysis.
- Monitoring traffic conditions across multiple intersections.

---

## 👥 Team Details

**Team Name: INNOV8**

**Project Title:** Smart Traffic Signal and Congestion Management System

**Controller:** ESP32

**Sensors:** 4 IR Sensors

---

## 📌 Applications

- Smart city traffic management.
- College and institutional campuses.
- Four-way road intersections.
- Automated traffic control demonstrations.
- Intelligent transportation systems.

---

## ⚠️ Limitations

- The current prototype uses four IR sensors for vehicle detection.
- Vehicle counting depends on the sensor placement and detection conditions.
- The system uses a fixed 10-second detection window.
- Emergency vehicle prioritization is not currently implemented.
- The current prototype is intended for demonstration and educational purposes, not direct deployment on public roads.

---

## 📄 Project Status

**Status: Prototype Developed**

The ESP32-based four-lane traffic management prototype is designed to detect vehicles, calculate lane priorities and control traffic signals automatically.

---

### Developed by INNOV8 🚦

*Building smarter traffic management through automation and embedded systems.*
