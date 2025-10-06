#ifndef PROIECTCONTI_H
#define PROIECTCONTI_H

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <DHT.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define RED_PIN    D1  // GPIO5 led rosu
#define GREEN_PIN  D2  // GPIO4 led verde
#define BLUE_PIN   D3  // GPIO0 led albastru
#define LED_ONBOARD D4 // GPIO2 LED-ul onboard
#define DHTPIN D5      // GPIO14 data temperatura
#define DHTTYPE DHT11
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1  // numărul de matrici
#define DATA_PIN D6    // GPIO12 pin data
#define CLK_PIN D0     // GPIO16 pin clk
#define CS_PIN D7     // GPIO13 pin selectie

// Declarații obiecte externe
extern DHT dht;
extern MD_MAX72XX matrix;
extern WiFiServer server;

//functii
void initializareHardware();
void procesareTemp(float&, float&, const String&);
void procesareComand(const String&);
void raspunsClient(WiFiClient, float&, float&, const String&);


#endif