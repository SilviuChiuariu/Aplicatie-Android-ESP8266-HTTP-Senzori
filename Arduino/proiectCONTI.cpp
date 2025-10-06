#include "proiectCONTI.h"

//vaiabile globale
DHT dht(DHTPIN, DHTTYPE); //se creeaza un obiect dht de tip DHT
MD_MAX72XX matrix = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN);  //se creaza un obiect matrix de tip max72
WiFiServer server(80);


void initializareHardware(){
  const char* ssid = "incercare";
  const char* password = "12345678";
  Serial.begin(115200);
  pinMode(LED_ONBOARD, OUTPUT);
  pinMode(RED_PIN, OUTPUT);   
  pinMode(GREEN_PIN, OUTPUT); 
  pinMode(BLUE_PIN, OUTPUT);  

  digitalWrite(LED_ONBOARD, HIGH);  // initial stins (logic inversat)
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, HIGH);

  WiFi.softAP(ssid, password);
  server.begin();
  Serial.println("Access Point started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  dht.begin();
  Serial.println("Pornire citire DHT11...");

  matrix.begin();
  matrix.control(MD_MAX72XX::INTENSITY, 5);  // luminozitate 0-15
  matrix.clear();
  Serial.println("Pornire matrix...");
}

void procesareTemp(float& temperature, float& humidity, const String& response){
  if(response == "TEMP"){
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
    // Verifică dacă senzorul a returnat valori valide
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Eroare la citirea senzorului DHT11!");
      return;
    }
    Serial.println("Temperatura: " + String(temperature) + " °C");
    Serial.println("Umiditate: " + String(humidity) + " %");
  }
}

void ledOn(){
  digitalWrite(LED_ONBOARD, LOW);  // Aprinde LED-ul (logic inversat)
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);
}

void ledOff(){
  digitalWrite(LED_ONBOARD, HIGH); // Stinge LED-ul
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);
}

void ledRed(){
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);
  digitalWrite(LED_ONBOARD, HIGH);
}

void ledGreen(){
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, LOW);
  digitalWrite(LED_ONBOARD, HIGH);
}

void ledBlue(){
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, HIGH);
  digitalWrite(LED_ONBOARD, HIGH);
}

void desenPatrat() {
  matrix.clear();
  for (uint8_t i = 1; i < 7; i++) {
    matrix.setPoint(1, i, true);
    matrix.setPoint(6, i, true);
    matrix.setPoint(i, 1, true);
    matrix.setPoint(i, 6, true);
  }
  Serial.println("Desenez PATRAT");
}

void desenTriunghi() {
  matrix.clear();

  // Triunghi echilateral cu vârful sus, umplut
  byte triunghi[] = {
    B00011110,
    B10011000,
    B10011000,
    B11111111,
    B11111111,
    B00011001,
    B00011001,
    B01111000
  };

  for (int i = 0; i < 8; i++) {
    matrix.setRow(i, triunghi[i]);
  }

  Serial.println("Desenez TRIUNGHI");
}


void desenCerc() {
  matrix.clear();
  byte cerc[] = {
    B00111100,
    B01111110,
    B11000011,
    B10000001,
    B10000001,
    B11000011,
    B01111110,
    B00111100
  };
  for (int i = 0; i < 8; i++) {
    matrix.setRow(i, cerc[i]);
  }
  Serial.println("Desenez CERC");
}

void jocPong() {
  matrix.clear();

  int x = 3, y = 3;     // Mingea - poziție inițială
  int dx = 1, dy = 1;   // Direcție minge

  int paletaStangaY = 4;   // Paleta stanga
  int paletaDreaptaY = 2;  // Paleta dreapta
  int dirPaletaStanga = 1;
  int dirPaletaDreapta = -1;

  for (int i = 0; i < 200; i++) {
    matrix.clear();

    // Deseneaza mingea
    matrix.setPoint(y, x, true);

    // Paleta stanga (coloana 0)
    matrix.setPoint(paletaDreaptaY - 1, 0, true);
    matrix.setPoint(paletaDreaptaY, 0, true);
    matrix.setPoint(paletaDreaptaY + 1, 0, true);
    matrix.setPoint(paletaDreaptaY + 2, 0, true);
    matrix.setPoint(paletaDreaptaY + 3, 0, true);



    // Paleta dreapta (coloana 7)
    matrix.setPoint(paletaStangaY - 1, 7, true);
    matrix.setPoint(paletaStangaY, 7, true);
    matrix.setPoint(paletaStangaY + 1, 7, true);
    matrix.setPoint(paletaStangaY + 2, 7, true);
    matrix.setPoint(paletaStangaY + 3, 7, true);


    matrix.update();
    delay(120);

    // Misca mingea
    x += -dx;
    y += dy;

    // Mingea atinge sus/jos
    if (y <= 0 || y >= 7) dy = -dy;

    // Coliziune cu paleta stanga
    if (x == 1 && y >= paletaStangaY - 1 && y <= paletaStangaY + 1)
      dx = -dx;

    // Coliziune cu paleta dreapta
    if (x == 6 && y >= paletaDreaptaY - 1 && y <= paletaDreaptaY + 1)
      dx = -dx;

    // Pierdere stanga
    if (x < 0) {
      matrix.clear();
      matrix.update();
      delay(1000);
      return;
    }

    // Pierdere dreapta
    if (x > 7) {
      matrix.clear();
      matrix.update();
      delay(1000);
      return;
    }

    // Miaca paletele automat sus-jos
    paletaStangaY += dirPaletaStanga;
    if (paletaStangaY <= 1 || paletaStangaY >= 6) dirPaletaStanga *= -1;

    paletaDreaptaY += dirPaletaDreapta;
    if (paletaDreaptaY <= 1 || paletaDreaptaY >= 6) dirPaletaDreapta *= -1;
  }
}

void procesareComand(const String& response){        // & ne obliga sa lucaram cu adresa obiectului original
  if (response == "ON") {                            // a.i. evitam copierea, iar const ne impiedica sa modificam 
    ledOn();                                         // obiectul original in functia noastra
    Serial.println("LED " + response);
  } 
  else if (response == "OFF") {
    ledOff();
    Serial.println("LED " + response);
  }
  else if (response == "RED") {
    ledRed();
    Serial.println("LED " + response);
  } 
  else if (response == "GREEN")  {
    ledGreen();
    Serial.println("LED " + response);
  } 
  else if (response == "BLUE")  {
    ledBlue();
    Serial.println("LED " + response);
        
  } 
  else if (response == "PATRAT"){
    desenPatrat();
  }
  else if (response == "TRIUNGHI"){
    desenTriunghi();
  }
  else if (response == "CERC"){
    desenCerc();
  }
    else if (response == "PONG"){
    jocPong();
  }
}

void raspunsClient(WiFiClient client, float& temperature, float& humidity, const String& response){
  if(client.peek() == '\n'){
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println();

    if(response == "TEMP"){
      client.println("Temperatura: " + String(temperature) + " °C");
      client.println("Umiditate: " + String(humidity) + " %");
    }
    else{
      String response2 = "<html><body>" +response+ "</body></html>";
      Serial.println(response2);
      client.println(response2);     // trimite la aplicatie rasp
    }
    Serial.println("Client disconnected");
  }
}
