/**
 * @file EMONCMSBanga.ino
 * @brief Controla um motor por PWM, monitora corrente e temperatura por termopar e envia dados de processo a um endpoint EmonCMS.
 *
 * Projeto: Controle PWM de Motor com Temperatura, Corrente e EmonCMS
 * Hardware alvo: ESP32
 * Autor/Mantenedor do portfólio: Lizardino1
 * Nota: Credenciais e identificadores sensíveis devem permanecer fora do controle de versão.
 */

#include "max6675.h"
#include <WiFi.h>
#include <HTTPClient.h>

#define BITRES 10 //Resolução em bits da range do PWM
#define FREQ 7000 //Frequência do PWM

int const Current_sensor = 32;
int const thermoDO = 19;
int const thermoCS = 23;
int const thermoCLK = 5;
int const motorpwm = 25;

long cont = 0;
int mode;
bool rampa;
float corrente, temperatura, temptemp;

MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);
HTTPClient http;

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverUrl = "http://YOUR_EMONCMS_HOST/input/post";
const char* apiKey = "YOUR_EMONCMS_API_KEY";


void setup() {
  Serial.begin(115200);
  pinMode(Current_sensor, INPUT);
  pinMode(motorpwm, OUTPUT);
  ledcAttach(motorpwm, FREQ, BITRES);

  WiFi.begin(ssid, password);


    while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Conectando ao WiFi...");
  }

    Serial.println("Conectado ao WiFi!");
    delay(500);
    mode = 1;
    rampa = true;
    temperatura = thermocouple.readCelsius();

}


float currentsampler() {

  unsigned int x=0;
  float AcsValue=0.0,Samples=0.0,AvgAcs=0.0,AcsValueF=0.0;

  for (int x = 0; x < 150; x++) {
  AcsValue = analogRead(Current_sensor);
  Samples = Samples + AcsValue;
  delay (3);
  }

  AvgAcs=Samples/150.0;

  AcsValueF = (3.27 - (AvgAcs * (5.0/4095)) )/0.182;
  return AcsValueF;
}

float checktemp(float temperatura) {

  temptemp = thermocouple.readCelsius();

  if (temptemp < (temperatura + temperatura*0.2) || temptemp > (temperatura - temperatura*0.2) ) {
    temperatura = temptemp;
  }

  return temperatura;
}

int modes() {

  if (millis() - cont >= 60000) {
    cont = millis();
    mode++;
    rampa = true;
  }
  if (mode == 1 && rampa) {
    for (int i = 0; i<100;i++) {
    ledcWrite(motorpwm, i);
    delay(70);
    }
    rampa = false;
  }
  else if (mode == 2 && rampa) {
    for (int i = 100; i<512;i++) {
    ledcWrite(motorpwm, i);
    delay(70);
    }
    rampa = false;
  }
  else if (mode == 3 && rampa) {
  for (int i = 512; i<1024;i++) {
    ledcWrite(motorpwm, i);
    delay(70);
    }
    rampa = false;
   }
  else if (mode == 4) {
    mode = 1;
  }
  return mode;

}

void enviaserv(int mode, float corrente, float temperatura) {

   String url = serverUrl;
  url += String(mode);
  url += ",T:";
  url += String(temperatura);
  url += ",A:";
  url += String(corrente);
  url += apiKey;
  Serial.println(url);


  if (WiFi.status() == WL_CONNECTED) {
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
      String payload = http.getString();
      Serial.println(payload);
    }
  }
  else if (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Queda de conexão!!!");

  }
  http.end();
}

void loop() {

  mode = modes();
  corrente = currentsampler();
  temperatura = checktemp(temperatura);


  Serial.print("Mode: ");
  Serial.println(mode);
  Serial.print("Amp: ");
  Serial.println(corrente);
  Serial.print("C: ");
  Serial.println(temperatura);

  enviaserv(mode, corrente, temperatura);
  delay(5000);

}
