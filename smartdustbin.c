FINAL CODE :-

#define BLYNK_TEMPLATE_ID "TMPL348FlZ9_d"
#define BLYNK_TEMPLATE_NAME "Smart Dustbin"
#define BLYNK_AUTH_TOKEN "GMDBGa-gXoOvO6DIxfSguhdL-Oer6Vv8"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <HardwareSerial.h>
#define TRIG_PIN 5
#define ECHO_PIN 18
#define MQ6_PIN 34   
HardwareSerial sim900(1);

char ssid[] = "1";        
char pass[] = "11111111"; 

const int BIN_EMPTY = 60; //empty
const int BIN_FULL  = 10; //full 

const int GAS_MIN = 200;
const int GAS_MAX = 2500;

float distance;
int gasValue;
int dustbinPercent;
int gasPercent;

bool binAlertSent = false;
bool gasAlertSent = false;

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2; // cm
}

void sendSMS(String msg) {
  sim900.println("AT+CMGF=1");
  delay(500);
  sim900.println("AT+CMGS=\"+917558191542\""); //number
  delay(500);
  sim900.println(msg);
  sim900.write(26);
  delay(3000);
  Serial.println("📩 SMS Sent: " + msg);
}

void setup() {
  Serial.begin(115200);
  sim900.begin(9600, SERIAL_8N1, 16, 17);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MQ6_PIN, INPUT);

  Serial.println("Connecting to WiFi...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Connected to Blynk Cloud!");
  delay(1000);
}

void loop() {
  Blynk.run();

  distance = getDistance();
  gasValue = analogRead(MQ6_PIN);

  dustbinPercent = map(distance, BIN_EMPTY, BIN_FULL, 0, 100);
  dustbinPercent = constrain(dustbinPercent, 0, 100);

  gasPercent = map(gasValue, GAS_MIN, GAS_MAX, 0, 100);
  gasPercent = constrain(gasPercent, 0, 100);

  Blynk.virtualWrite(V0, dustbinPercent);  
  Blynk.virtualWrite(V1, gasPercent);      

  if (dustbinPercent >= 80 && !binAlertSent) {
    Blynk.logEvent("dustbin_full", " Dustbin is 80% full!");
    sendSMS("Smart Dustbin Alert: Bin is 80% full.");
    binAlertSent = true;
  }

  if (gasPercent >= 60 && !gasAlertSent) {
    Blynk.logEvent("gas_alert", "⚠️ High LPG gas level detected!");
    sendSMS("Smart Dustbin Alert: LPG gas detected!");
    gasAlertSent = true;
  }

  if (dustbinPercent < 70) binAlertSent = false;
  if (gasPercent < 50) gasAlertSent = false;

  Serial.println("-------------------------------------");
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
  Serial.print("Dustbin Level: "); Serial.print(dustbinPercent); Serial.println(" %");
  Serial.print("Gas Value: "); Serial.print(gasValue);
  Serial.print(" → Gas %: "); Serial.println(gasPercent);
  Serial.println("-------------------------------------");

  delay(3000);
}
