#include <Arduino.h>

#define pin1 18
#define pin2 19
#define pin3 21
#define pin4 22

const int stepsPerRevolution = 2048;  // 28BYJ-48 单相励磁：64步×64减速比=4096步/圈
const int rotationspeed = 5;  // 每步延时 ms（太快电机会抖不转，建议 5~10）

// put function declarations here:
int myFunction(int, int);

void stepMotor(int step){
  switch (step){
    case 0:
    digitalWrite(pin1,HIGH);
    digitalWrite(pin2,HIGH);
    digitalWrite(pin3,LOW);
    digitalWrite(pin4,LOW);
    break;
    case 1:
    digitalWrite(pin1,LOW);
    digitalWrite(pin2,HIGH);
    digitalWrite(pin3,HIGH);
    digitalWrite(pin4,LOW);
    break;
    case 2:
    digitalWrite(pin1,LOW);
    digitalWrite(pin2,LOW);
    digitalWrite(pin3,HIGH);
    digitalWrite(pin4,HIGH);
    break;
    case 3:
    digitalWrite(pin1,HIGH);
    digitalWrite(pin2,LOW);
    digitalWrite(pin3,LOW);
    digitalWrite(pin4,HIGH);
    break;
  }
}
void RotateClockWise(int steps)
{
    for (int i=0;i<steps;i++){
      stepMotor(i%4);
      delay(rotationspeed);
    }
}
void RotateCounterClockWise(int steps)
{
    for (int i=0;i<steps;i++){
      stepMotor(3-(i%4));
      delay(rotationspeed);
    }
}
void RotateAngle(float degree){
  int steps=(degree/360.0)*stepsPerRevolution;
  if (steps>0){
  RotateClockWise(steps);
  }else{
    RotateCounterClockWise(-steps);
  }
} 
void setup() {
  // put your setup code here, to run once:
  pinMode(pin1,OUTPUT);
  pinMode(pin2,OUTPUT);
  pinMode(pin3,OUTPUT);
  pinMode(pin4,OUTPUT);
  Serial.begin(9600);
  Serial.println("Hello World!");
  //int result = myFunction(2, 3);
}
void loop() {
  Serial.println("Rotating motor Clockwise");
  RotateClockWise(stepsPerRevolution);
  delay(1000);
  Serial.println("Rotating motor Counter Clockwise");
  RotateCounterClockWise(stepsPerRevolution);
  delay(1000);
  Serial.println("Rotating motor 90 degrees");
  RotateAngle(90);
  delay(1000);
  // put your main code here, to run repeatedly:
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}