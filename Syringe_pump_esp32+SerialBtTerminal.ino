#include "BluetoothSerial.h"
int n;
String s;
int steps = 6400;
int i=0;
int pwidth=10;

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#define M0 18
#define M1 19
#define M2 21

const int dirPin = 23;
const int stepPin = 22;
const int EN_PIN   = 17;


 
BluetoothSerial SerialBT;
 
void setup() {
  Serial.begin(115200);
  SerialBT.begin("SyringePump(kun)"); //Bluetooth device name
  Serial.println("The device started, now you can pair it with bluetooth!");

  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);

  digitalWrite(dirPin,1); //clockwise , forward

  digitalWrite(M0,1); 
  digitalWrite(M1,0); 
  digitalWrite(M2,1); // by default, 6400 steps
}
 
void loop() {

  if (SerialBT.available()) {
    s = SerialBT.readStringUntil('\n'); //reads everything up to newline(\n) , leaves carriage return(\r)
    s.trim();  // "A/r" is not equal to "A" , removing \r
    n = s.toInt(); //string to integer
  }

  if(s == "a") oneXspeed();
  if(s == "b") twoXspeed();
  if(s == "c") threeXspeed();
  if(s == "d") fourXspeed();
  if(s == "r") refill();
  if(s == "x") forward();
  if(s == "y") backward();

  if(n!=0) moveSteps(n);
  n=0;
  s= " ";
}

void oneXspeed() {
  Serial.println(s); 
  digitalWrite(M0,1); 
  digitalWrite(M1,0); 
  digitalWrite(M2,1); 
  steps=6400; 
  SerialBT.println("6400 steps");
  } //6400 steps   

void twoXspeed() {
  Serial.println(s); 
  digitalWrite(M0,0); 
  digitalWrite(M1,0); 
  digitalWrite(M2,1); 
  steps=3200; 
  SerialBT.println("3200 steps");
  }  //3200 steps

void threeXspeed() {
  Serial.println(s); 
  digitalWrite(M0,1); 
  digitalWrite(M1,1); 
  digitalWrite(M2,0); 
  steps=1600; 
  SerialBT.println("1600 steps");
  } //1600 steps 

void fourXspeed() {
  Serial.println(s); 
  digitalWrite(M0,0); 
  digitalWrite(M1,1); 
  digitalWrite(M2,0); 
  steps=800; 
  SerialBT.println("800 steps");
  }  //800 steps 

void refill() {
  Serial.println(s); 
  digitalWrite(M0,0); 
  digitalWrite(M1,0); 
  digitalWrite(M2,0); 
  steps=200; 
  SerialBT.println("refill,200 steps");
  }  //200 steps 

void forward() {
  digitalWrite(dirPin,1); 
  SerialBT.println("forward");
  } //clockwise

void backward() {
  digitalWrite(dirPin,0); 
  SerialBT.println("backward");
  } //anticlockwise

void moveSteps(int n) {
   Serial.println("moving " + String(n) + " steps.");
   SerialBT.println("moving " + String(n) + " steps.");

   digitalWrite(EN_PIN, LOW); //Enables the motor

   for(i=0; i <= n; i++) {
   digitalWrite(stepPin,1);
   delay(pwidth);
   digitalWrite(stepPin,0);
   delay(pwidth);
   }

   digitalWrite(EN_PIN, HIGH); //Disables the motor
}