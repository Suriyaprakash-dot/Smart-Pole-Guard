
#include <ZMPT101B.h>
#define BLYNK_TEMPLATE_ID "TMPL32ir5itP1"
#define BLYNK_TEMPLATE_NAME "Smart Pole Guard"
#define BLYNK_AUTH_TOKEN "pH6pRcp9a7qrMYS6IrqySyzIZAXih-7c"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
char auth[] = BLYNK_AUTH_TOKEN;

 char ssid[] = "iPhone 16"; 
 char pass[] = "08092005"; 


#define SENSITIVITY 500.0f


ZMPT101B voltageSensor(39, 50.0);
#define current_sensor 36
float current_value=0;

#define RELAY_PIN  26

BLYNK_WRITE(V2) {
  int relayState = param.asInt(); // Get button value (0 or 1)
  digitalWrite(RELAY_PIN, relayState);
  Serial.println("State Changed");
}

void setup()
 {
  Serial.begin(115200);
  voltageSensor.setSensitivity(SENSITIVITY);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); 
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
}

void loop() {
  
  float voltage = voltageSensor.getRmsVoltage();
  voltage=voltage/2.93;
  if(voltage<60) voltage=0;
  Serial.print("AC Voltage:");
  Serial.println(voltage);
  Blynk.virtualWrite(V0,voltage);
  delay(500);
  current_value=analogRead(current_sensor);
  Serial.print("AC Current:");
  current_value=current_value/2700;
  Serial.println(current_value);
  Blynk.virtualWrite(V1,current_value);
 delay(500);
 if(current_value>0.20 && current_value<0.30)
 {
   Blynk.virtualWrite(V3,"Line Fault Detected @SPG01");
 }
 else
 {
   Blynk.virtualWrite(V3,"Line Normal         ");
 }
 

}
