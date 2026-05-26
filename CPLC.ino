
#include "Chassis.h"
#include "LineSensor.h"
#include <PLC.h>

#define Forward1 moveForward(12000);
#define Forward2 moveForward(19000);
#define Forward3 moveForward(21000);

//Chassis chassis(9,7,12,10,8,13,11,49,48);
Chassis chassis;
LineSensor lineSensor;

/* I/O Pin
 * Turn ON the LED by setting the pin to LOW
 * Turn OFF the LED by setting the pin to HIGH
 */
int BUZpin = 6;
PLC mplc;

int Step;
int d;

int Tcount =1;

bool pause = false;
bool start =false;

Landmark gLM;


void setup()
{
  Serial.begin(9600);
  
  // Configure the encoder count for rotating 180 degree.
  chassis.setRotate180(13500);
  Step=0;
  pinMode(BUZpin, OUTPUT);
  mplc.setDI(A4,A4,A5,A5,A5);
  mplc.setDQ(A0,A1,A2,A3);
  sys_starting();
 
}

void sys_starting()
{
//  d=mplc.DI(X0);
  mplc.DQ(Y0,1);
  mplc.DQ(Y1,0);
  mplc.DQ(Y2,0);
  mplc.DQ(Y3,0);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,0);
  mplc.DQ(Y1,1);
  mplc.DQ(Y2,0);
  mplc.DQ(Y3,0);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,0);
  mplc.DQ(Y1,0);
  mplc.DQ(Y2,1);
  mplc.DQ(Y3,0);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,0);
  mplc.DQ(Y1,0);
  mplc.DQ(Y2,0);
  mplc.DQ(Y3,1);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,0);
  mplc.DQ(Y1,1);
  mplc.DQ(Y2,0);
  mplc.DQ(Y3,1);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,1);
  mplc.DQ(Y1,0);
  mplc.DQ(Y2,1);
  mplc.DQ(Y3,0);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,1);
  mplc.DQ(Y1,1);
  mplc.DQ(Y2,1);
  mplc.DQ(Y3,1);
  mplc.IOP();
  delay(500);
  mplc.DQ(Y0,0);
  mplc.DQ(Y1,0);
  mplc.DQ(Y2,0);
  mplc.DQ(Y3,0);
  mplc.IOP();
  analogWrite(BUZpin, 100);
  delay(300);
  analogWrite(BUZpin, 0);
  
}
void loop()
{
  // To enable/disable the main program
  if (Step == 0)
  {
    mplc.DQ(Y0,1);
    mplc.DQ(Y1,0);
    mplc.DQ(Y2,0);
    mplc.DQ(Y3,0);
    mplc.IOP();
    Landmark lm = lineSensor.findLM();
    if (lm==LM_Line)
    {
      Step =1;
      analogWrite(BUZpin, 250);
      delay(100);
      analogWrite(BUZpin, 0);
    }
  } else if (Step == 1){
    mplc.IOP();
    d=mplc.DI(X0);
    if (d==0){
      Step =2;
    }
      
  } else if (Step == 2) {
  
    gLM=follow();

    if (gLM == LM_RightJoint)
    {
      Step = 3;
      
    }
  } else if (Step == 3) {
   
      chassis.move(0,150);
      while(abs(chassis.readEncoder(0)) <1800);

      chassis.rotate(-65,100);
      
      Step =4;
  } else if (Step ==4) {

    
    gLM=follow();
    
    if (gLM ==LM_LeftJoint)
      Step =5;
  } else if (Step ==5) {
/*       
 *        Fill the Program Code
 *        
 *        
 */
      chassis.move(0,150);
      while(abs(chassis.readEncoder(0)) <1800);
      chassis.rotate(65,100);
    
     delay(50);
     Step =6;
  } else if (Step ==6) {
    
    gLM = follow();
    
    if (gLM ==LM_LeftJoint)
      Step =7;
  } else if (Step ==7) {
    mplc.DQ(Y0,1);
    mplc.DQ(Y1,0);
    mplc.DQ(Y2,1);
    mplc.DQ(Y3,0);
    mplc.IOP();
    chassis.move(0,150);
    while(abs(chassis.readEncoder(0)) <6000);
    delay(500);
    chassis.move(0,0);
    delay(1000);
    Step=0;

  }
 
}

 

/*
 * Modify this function to follow a line automatically.
 */
Landmark follow()
{
  Landmark lm = lineSensor.findLM();
  
  String s = "";
  switch(lm)
  {
    case LM_NotFound:
      s = "Not Found";
      chassis.move(0,0);
      delay(500);
      break;
    
    case LM_Line:
      s = "Line";
      chassis.move(0,160);
      while(abs(chassis.readEncoder(0))<80);
      //delay(1000);
      chassis.move(0,0);
     // delay(1000);
      break;

    case LM_Line_RightShifted:
      s = "Right Shifted";
      chassis.rotate(1,50);
      delay(30);
      break;

    case LM_Line_LeftShifted:
      s = "Left Shifted";
      chassis.rotate(-1,50);
      delay(20);
      break;
      
    case LM_CrossMark:
      s = "Cross Mark";
      chassis.move(0,200);
      while (abs(chassis.readEncoder(0))<500);
      chassis.move(0,0);
      break;
      
    case LM_LeftJoint:
      s = "Left Joint";
 //     chassis.move(0,150);
  //    while(abs(chassis.readEncoder(0)) <1800);
  //    chassis.rotate(80,150);
  //    delay(50);
     break;

    case LM_RightJoint:
      s = "Right Joint";
 //    chassis.move(0,150);
  //   while(abs(chassis.readEncoder(0)) <1800);
  //   chassis.rotate(-70,150);
  //   delay(50);

     break;

    case LM_TJoint:
      s = "T Joint";
      if (Tcount <1)
      {
        //start=true;
      chassis.move(0,150);
      while(abs(chassis.readEncoder(0)) <1800);
      chassis.move(0,0);
     //  Tcount++;
      delay(500);
     // setPause(1);
      }
      break;
  }
//  Serial.println(s);
  return lineSensor.findLM();
}


void moveForward(int value)
{
  chassis.move(0,150);
  while(abs(chassis.readEncoder(0)) < value);
  chassis.move(0,0);
  delay(3000);
}

void TurnLeft()
{
  chassis.rotate(-60,150);
  delay(1000);
  }


void TurnRight()
{
  chassis.rotate(80,150);
  delay(1000);
}

void Stop()
{
  setPause(true);
  chassis.move(0,0);
}

void serialEvent()
{
  String str;
  while(Serial.available())
  {
    str = Serial.readString();
    str.trim();
    Serial.println(str);
  }
  
//  int value = str.substring(0,1).toInt();
  chassis.move(str.toInt(),150);

//  switch(value)
//  {
//    default:
//      chassis.move(0,150);
//      break;
//  }
}

void setPause(bool value)
{
  if(value)
  {
    pause = true;
//    digitalWrite(led4Pin, HIGH);
    chassis.move(0,0);
  }
  else
  {
    pause = false;
//    digitalWrite(led4Pin, LOW);
  }
}
