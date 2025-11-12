#define led D5

#include <Arduino.h>
#if defined(ESP32)
  #include <WiFi.h>
#elif defined(ESP8266)
  #include <ESP8266WiFi.h>
#endif
#include <FirebaseESP8266.h>

#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

#define WIFI_SSID "MAHMUD"
#define WIFI_PASSWORD "12345678"

#define API_KEY "AIzaSyDIascbB2rWt2RCPc8StAHCo8HAY-63GRw"
#define DATABASE_URL "https://led-47e4d-default-rtdb.firebaseio.com/" 

FirebaseData fbdo;

FirebaseAuth auth;
FirebaseConfig config;

int fireStatus = 0;

void setup(){

  pinMode(led, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  if (Firebase.signUp(&config, &auth, "", "")){
    Serial.println("ok");
  }
  else{
    Serial.printf("%s\n", config.signer.signupError.message.c_str());
  }

  config.token_status_callback = tokenStatusCallback; 
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}


void loop(){


  if (Firebase.getString(fbdo, "/LED")) {
  if  (fbdo.dataType() == "string")
    {
      String Status = fbdo.stringData();
      if (Status == "ON") {                                                        
      Serial.println("Led Menyala");                        
      digitalWrite(led, HIGH); 
      }
      else if (Status == "OFF") {                                                 
      Serial.println("led Mati");
      digitalWrite(led, LOW);                                               
      }
      else {Serial.println("Silahkan hanya isi dengan ON atau OFF");}
    }
  }

}