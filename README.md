# 📱 ESP8266 Android Control Application

An Android application developed during my summer internship at **Continental**, designed to communicate with an **ESP8266** over a local Wi-Fi network using **HTTP**.

The ESP8266 creates its own Wi-Fi access point and acts as a simple HTTP server. The Android application connects to this network and allows the user to control different hardware components and read sensor data.

## 🚀 Features

### LED Control

The application can control the ESP8266 onboard LED and an external LED.

Available commands:

* `ON` – turn the LED on
* `OFF` – turn the LED off

### RGB LED

The application can control an RGB LED through three separate commands:

* 🔴 `RED`
* 🟢 `GREEN`
* 🔵 `BLUE`

### Temperature & Humidity

A **DHT11 sensor** is connected to the ESP8266.

The Android application sends:

```text
GET /TEMP
```

The ESP8266 reads the sensor and returns:

* 🌡️ Temperature in °C
* 💧 Humidity in %

The ESP8266 also checks whether the sensor returned valid values.

### MAX7219 LED Matrix

The project uses an **8×8 LED matrix controlled by the MAX72XX library**.

The Android application can send commands to display:

* ⬜ Square
* 🔺 Triangle
* ⚪ Circle

The shapes are generated directly on the ESP8266 by controlling individual pixels of the matrix.

### 🎮 Pong Game

A simple **Pong-style game** was implemented directly on the 8×8 LED matrix.

The ESP8266 controls:

* 🟢 Ball movement
* 🏓 Two paddles
* ↕️ Automatic paddle movement
* 💥 Ball collisions with the top and bottom borders
* 💥 Paddle collision detection
* ❌ Game-over conditions

The game is started from the Android application using:

```text
GET /PONG
```

## 📡 Communication

Communication between the Android application and ESP8266 is performed using **HTTP requests over a local Wi-Fi network**.

The ESP8266 creates an access point:

```text
SSID: incercare
Password: 12345678
```

The ESP8266 receives HTTP requests on port `80`.

Example:

```text
http://192.168.4.1/RED
http://192.168.4.1/TEMP
http://192.168.4.1/PONG
```

The ESP8266 parses the HTTP request, extracts the command and executes the corresponding operation.

## 📱 Android Application

The Android application uses several Fragments to separate the different functionalities:

* `FragmentLed` – LED ON/OFF control
* `FragmentLedRGB` – RGB LED control
* `FragmentMatrice` – LED matrix and Pong control
* `FragmentTemperatura` – DHT11 temperature and humidity

A navigation drawer allows the user to switch between these sections.

The application uses **OkHttp** to send HTTP requests to the ESP8266.

A separate thread is used for network communication so that HTTP requests do not block the Android UI.

## 📶 Wi-Fi Without Internet

One of the important parts of the Android implementation is the handling of the ESP8266's Wi-Fi network.

Since the ESP8266 creates a local access point without Internet access, the application uses Android's `ConnectivityManager` and `NetworkCallback` to bind the application process to the ESP8266 network.

This allows the application to communicate with the ESP8266 even when the Wi-Fi network does not provide Internet access.

## 🔧 Hardware

* ESP8266
* DHT11 temperature & humidity sensor
* Onboard LED
* RGB LED
* 8×8 MAX7219 LED matrix

## 🛠️ Technologies

### Android

* Java
* Android Studio
* Android Fragments
* XML layouts
* OkHttp
* Android ConnectivityManager

### ESP8266

* Arduino IDE
* ESP8266 Wi-Fi
* HTTP server
* DHT11
* MD_MAX72XX
* GPIO control

## ▶️ Running the Project

### ESP8266

1. Open the ESP8266 project in **Arduino IDE**.
2. Install the required libraries:

   * ESP8266WiFi
   * DHT
   * MD_MAX72XX
   * SPI
3. Connect the ESP8266 and upload the program.
4. The ESP8266 will create its own Wi-Fi network.

### Android

1. Open the Android project in **Android Studio**.
2. Build and install the application on an Android device.
3. Connect the device to the ESP8266 Wi-Fi network.
4. Start the application.
5. Use the navigation menu to control the connected hardware.

The Android application communicates with the ESP8266 using:

```text
http://192.168.4.1/<command>
```
