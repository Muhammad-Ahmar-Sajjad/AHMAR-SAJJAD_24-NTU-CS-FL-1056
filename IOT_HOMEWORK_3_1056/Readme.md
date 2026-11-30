# ESP32 Wi-Fi Connection Using Static IP Address

## 1. Project Overview

In this project, ESP32 is connected to a Wi-Fi network using a Static IP address instead of getting an IP address automatically through DHCP.

The project is developed using VS Code, PlatformIO, Arduino Framework and Wokwi Simulator.

## 2. Objectives

- Understand the difference between DHCP and Static IP.
- Connect ESP32 in Station (STA) mode.
- Assign a Static IP address manually.
- Configure Gateway, Subnet Mask and DNS.
- Connect ESP32 to Wi-Fi.
- Display network details on Serial Monitor.

## 3. Hardware and Software

### Hardware
- ESP32 DevKit V1

### Software
- Visual Studio Code
- PlatformIO IDE
- Wokwi Simulator
- Arduino Framework

## 4. Wi-Fi Configuration

| Parameter | Value |
|---|---|
| SSID | Wokwi-GUEST |
| Password | Empty |
| Wi-Fi Mode | Station (STA) |
| IP Address | 10.10.0.3 |
| Gateway | 10.10.0.1 |
| Subnet Mask | 255.255.255.0 |
| Primary DNS | 8.8.8.8 |
| Secondary DNS | 8.8.4.4 |

## 5. Program Working

1. Include the `WiFi.h` library to use ESP32 Wi-Fi functions.
2. Define Wi-Fi name, password and network settings.
3. Set ESP32 to Station mode using `WiFi.mode(WIFI_STA)`.
4. Configure Static IP, Gateway, Subnet Mask and DNS using `WiFi.config()`.
5. Connect ESP32 to Wi-Fi using `WiFi.begin()`.
6. Check the connection using `WiFi.status()` and `WL_CONNECTED`.
7. Display the connection status and network details on Serial Monitor.

## 6. How to Run

1. Open the project in VS Code.
2. Make sure PlatformIO and Wokwi extensions are installed.
3. Build the project using PlatformIO.
4. Start the Wokwi Simulator.
5. Open Serial Monitor and set baud rate to 115200.
6. Check the Wi-Fi connection status and displayed network details.

## 7. Expected Output

```text
Static IP Configuration Successful!

WiFi Connected Successfully!

Network Configuration:

IP Address: 10.10.0.3
Gateway: 10.10.0.1
Subnet Mask: 255.255.255.0
Primary DNS: 8.8.8.8
Secondary DNS: 8.8.4.4
```

## 8. Conclusion

In this project, ESP32 was configured to connect to Wi-Fi using a manually assigned Static IP address.

We learned how to configure IP address, Gateway, Subnet Mask and DNS, and display the network information through Serial Monitor.

## 9. Author

**Name:** Ahmar Sajjad

**Course:** Embedded IoT Systems

**Instructor:** Dr. Nasir Mahmood