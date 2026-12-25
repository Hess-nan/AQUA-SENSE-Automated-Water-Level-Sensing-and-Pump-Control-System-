#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include "secret.h"

// Definisi pin JSN-SR04T 
#define pintrig 12
#define pinecho 13

// Definisi pin relay pompa
#define pinRelay 32

// setpoint 
#define setpoint  30 // cm

// Threshold error untuk menghidupkan/mematikan pompa
#define ERROR_THRESHOLD  5.0 // cm

bool statusPompa = false;
bool statusToren = false;

// Parameter Toren (HARUS DITENTUKAN DULU)
#define diameter 69 //cm
#define tinggiToren 9700 //cm
#define tinggiSensor 6700 //cm
#define jarakMinSensor 25 //cm

// pin led 
#define ledRed 4
#define ledGreen 2
bool ledStatus = false;


// membuat objek WiFiClient dan PubSubClient
WiFiClient espClient;
PubSubClient client(espClient);

// Koneksi Wifi
void setup_wifi(){
  delay(10);
  Serial.println("Menghubungkan ke WiFi....");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi terhubung");
  Serial.print("Alamat IP: ");
  Serial.println(WiFi.localIP());
}

// Konekso MQTT
void reconnect(){
  while(!client.connected()){
    Serial.print("Menghubungkan ke MQTT");
    String clientID = "ESP32Client-";
    clientID += String(random(0xffff), HEX);

    if (client.connect(clientID.c_str())){
      Serial.println("Terhubung ke broker MQTT");
    }else{
      Serial.print("Gagal, state: ");
      Serial.print(client.state());
      delay(2000);
    }
  }
}

// Fungsi mengirim Json 
void sendJSON(float jarakRatarata, bool statusPompa, float volumeTerukur, bool statusToren, float persentase) {

  JsonDocument doc;

  doc["jarak"] = jarakRatarata;
  doc["statusPompa"] = statusPompa;
  doc["volume"] = volumeTerukur / 1000.0f;
  doc["statusVolume"] = statusToren;
  doc["persentase"] = persentase;

  String jsonData;
  serializeJson(doc, jsonData);

  Serial.println(jsonData);

  if (client.publish(MQTT_TOPIC, jsonData.c_str())) {
      Serial.println("Data berhasil dikirim ke broker MQTT");
  } else {
      Serial.println("Gagal mengirim data");
  }
}

// Millis untuk pengirima data ke broker MQTT
unsigned long intervalMQTT = 1000;
unsigned long lastMQTT = 0;

// Millis untuk pembacaan JSN-SR04T
unsigned long intervalJSN = 50;
unsigned long lastJSN = 0;

float totalJarak = 0;
int sampel = 0;
float jarakRatarata = 0;


void setup() {
  Serial.begin(9600);
  pinMode(pintrig, OUTPUT);
  pinMode(pinecho, INPUT);
  pinMode(pinRelay, OUTPUT);
  pinMode(ledRed, OUTPUT);
  pinMode(ledGreen, OUTPUT);

  setup_wifi();
  client.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {

  if (WiFi.status() != WL_CONNECTED){
    setup_wifi();
  }

  if (!client.connected()){
    reconnect();
  }

  client.loop();
  
  unsigned long currentMillis = millis();


  if (currentMillis - lastJSN >= intervalJSN){
    lastJSN = currentMillis;
    digitalWrite(pintrig, LOW);
    delayMicroseconds(2);
    digitalWrite(pintrig, HIGH);
    delayMicroseconds(20);
    digitalWrite(pintrig, LOW);
    
    long durasi = pulseIn(pinecho, HIGH, 30000);
    float jarak = durasi * 0.034 / 2; // cm

    if (jarak > 20 && jarak < 400){
      totalJarak += jarak;
      sampel ++;
    }
  }


  float luasAlas = (PI * pow(diameter, 2)) / 4.0f;

  // Kapasitas fisik toren
  float volumeTotal = luasAlas * (tinggiToren - jarakMinSensor);

  // Jarak rata-rata sensor
  jarakRatarata = totalJarak / sampel;

  // Tinggi air berdasarkan posisi sensor
  float tinggiAir = constrain(tinggiToren - jarakRatarata, 0, tinggiToren - jarakMinSensor);


  // Volume air dalam cm3
  float volumeTerukur = luasAlas * tinggiAir;

  // Persentase kapasitas toren
  float persentase = (volumeTerukur / volumeTotal) * 100.0;

  // Status toren
  statusToren = (persentase >= 95.0f);
  
    
  // kontrol pompa
  if (jarakRatarata > setpoint + ERROR_THRESHOLD && !statusPompa) {
      digitalWrite(pinRelay, HIGH);
      statusPompa = true;
      digitalWrite(ledGreen, !ledStatus);
      digitalWrite(ledRed, ledStatus);

  } 
  else if (jarakRatarata < setpoint - ERROR_THRESHOLD && statusPompa) {
      digitalWrite(pinRelay, LOW);
      statusPompa = false;
      digitalWrite(ledGreen, ledStatus);
      digitalWrite(ledRed, !ledStatus);
  }


  // mengirim data Json
  if (currentMillis - lastMQTT >= intervalMQTT){
    lastMQTT = currentMillis;
    sendJSON(jarakRatarata, statusPompa, volumeTerukur, statusToren, persentase);

    // Tampilan Variabel 
    Serial.print("Jarak: ");Serial.print(jarakRatarata);
    Serial.print(" | Status Pompa: ");Serial.print(statusPompa ? "ON" : "OFF");
    Serial.print(" | Volume: ");Serial.print(volumeTerukur / 1000.0f);
    Serial.print(" | Status Volume: ");Serial.print( statusToren ? "Penuh" : "Kosong");
    Serial.print(" | Persentase: ");Serial.print(persentase);Serial.println("%");

    totalJarak = 0;
    sampel=0;
  }
  
}

/**
 data yang mau dikirim ke broker MQTT dalam format JSON
  {
    "jarak": jarakRatarata,
    "statusPompa": statusPompa
    "Volume": volume
    "statusVolume": statusVolume
    "persentase": persentase
  }
 */





