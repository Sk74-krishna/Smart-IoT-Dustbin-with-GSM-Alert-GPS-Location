#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <Servo.h>

// -------- PINS ----------
#define trigPin 2
#define echoPin 5
#define irPin 7
#define buzzer 6
#define servoPin 10

// -------- GSM + GPS ----------
SoftwareSerial gsm(8, 9);      // GSM TX->8 RX->9
SoftwareSerial gpsSerial(4, 3); // GPS TX->4 RX->3

TinyGPSPlus gps;
Servo myServo;

bool messageSent = false;
int fullDistance = 2;

String phoneNumber = "+919322570927";  // CHANGE NUMBER

// Default location
String defaultLat = "20.8818647";
String defaultLng = "77.747173";

void setup() {

  Serial.begin(9600);
  gsm.begin(9600);
  gpsSerial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(buzzer, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(0);

  Serial.println("=================================");
  Serial.println("SMART IOT DUSTBIN SYSTEM STARTED");
  Serial.println("=================================");

  delay(5000);

  checkGSM();
}

void loop() {

  readGPS();

  int distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if(distance < fullDistance){

    Serial.println("Dustbin FULL detected!");
    digitalWrite(buzzer, HIGH);

    if(!messageSent){
      sendSMS();
      messageSent = true;
    }

  } else {
    digitalWrite(buzzer, LOW);
    messageSent = false;
  }

  // IR Lid Control
  if(digitalRead(irPin) == LOW){
    Serial.println("IR detected - Opening Lid");
    myServo.write(90);
    delay(5000);
    myServo.write(0);
    Serial.println("Lid Closed");
  }

  delay(1000);
}

// ---------------- ULTRASONIC ----------------
int getDistance(){

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if(duration == 0){
    Serial.println("Ultrasonic Timeout!");
    return 999;
  }

  return duration * 0.034 / 2;
}

// ---------------- GPS ----------------
void readGPS(){

  while(gpsSerial.available()){
    gps.encode(gpsSerial.read());
  }

  if(gps.location.isValid()){
    Serial.print("GPS: ");
    Serial.print(gps.location.lat(),6);
    Serial.print(", ");
    Serial.println(gps.location.lng(),6);
  } else {
    Serial.println("GPS not fixed yet...");
  }
}

// ---------------- GSM CHECK ----------------
void checkGSM(){

  Serial.println("Checking GSM Module...");

  sendCommand("AT",2000);
  sendCommand("AT+CPIN?",2000);
  sendCommand("AT+CSQ",2000);
  sendCommand("AT+CREG?",2000);

  Serial.println("GSM Check Completed.");
}

// ---------------- SEND SMS ----------------
void sendSMS(){

  Serial.println("Preparing SMS...");

  String latitude;
  String longitude;

  if(gps.location.isValid()){
    latitude = String(gps.location.lat(),6);
    longitude = String(gps.location.lng(),6);
    Serial.println("Using LIVE GPS location");
  }
  else{
    latitude = defaultLat;
    longitude = defaultLng;
    Serial.println("Using DEFAULT location");
  }

  String message = "Dustbin is FULL!\n";
  message += "Location:\n";
  message += "https://www.google.com/maps?q=";
  message += latitude;
  message += ",";
  message += longitude;

  sendCommand("AT",1000);
  sendCommand("AT+CMGF=1",1000);

  gsm.print("AT+CMGS=\"");
  gsm.print(phoneNumber);
  gsm.println("\"");
  delay(1000);

  gsm.print(message);
  delay(500);

  gsm.write(26);   // CTRL+Z
  delay(5000);

  Serial.println("SMS Sent Successfully!");
}

// ---------------- SEND AT COMMAND ----------------
void sendCommand(String command, int waitTime){

  gsm.println(command);
  delay(waitTime);

  while(gsm.available()){
    Serial.write(gsm.read());
  }
}