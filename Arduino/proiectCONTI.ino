#include "proiectCONTI.h"

void setup() {
  initializareHardware();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    float temperature, humidity;
    String response;
    
    Serial.println("New client connected");
    String request = client.readStringUntil('\r');     // request ul trims catre placa GET/OFF HTTP/1.1
    Serial.println(request);

    //Extragem raspunsul din request si il purificam
    int start = request.indexOf("GET /") + 5;
    int end = request.indexOf("HTTP/");
    response = request.substring(start, end);
    Serial.println(response);
    response.trim();

    //Procesare temp si umiditate 
    procesareTemp(temperature, humidity, response);
    
    // Proceseaza Led ON OFF RED BLUE GREEN
    procesareComand(response);
   
    // Răspuns HTTP
    raspunsClient(client, temperature, humidity, response);
  }
} 





