#include<Servo.h>

int pin_Y_R = 2;
int pin_T_R = 3;
int pin_O_R = 4;

int sw_st_Y = 1;
int sw_st_T = 1;
int sw_st_O = 1;


int L_L = 8;
int R_L = 9;
int F_L = 10;
int B_L = 11;
int O_L = 12;

int O_SEC = 5000; //5秒間降りる


int pin_Y_W_1 = A0;
int pin_T_W_1 = 5;
int pin_O_W_1 = A2;
int pin_Y_W_2 = A3;
int pin_T_W_2 = 6;
int pin_O_W_2 = A5;
int pin_Y_W_2_1 = A6;
int pin_Y_W_2_2 = A7;

int S_pin = A1;

Servo myservo;

void setup() {
  Serial.begin(9600);
  
  pinMode(L_L,INPUT);
  pinMode(R_L,INPUT);
  pinMode(F_L,INPUT);
  pinMode(B_L,INPUT);
  pinMode(O_L,INPUT);
  pinMode(pin_Y_R,INPUT);
  pinMode(pin_T_R,INPUT);
  pinMode(pin_O_R,INPUT);
  pinMode(pin_Y_W_1,OUTPUT);
  pinMode(pin_Y_W_2_1,OUTPUT);
  pinMode(pin_T_W_1,OUTPUT);
  pinMode(pin_O_W_1,OUTPUT);
  pinMode(pin_Y_W_2,OUTPUT);
  pinMode(pin_Y_W_2_2,OUTPUT);
  pinMode(pin_T_W_2,OUTPUT);
  pinMode(pin_O_W_2,OUTPUT);

  myservo.attach(S_pin);
}

void loop() {

  
  while(sw_st_Y == 1){

    sw_st_Y = digitalRead(pin_Y_R);
    Serial.println(sw_st_Y);
    if(sw_st_Y == 0){
      Serial.println("push");
      while(sw_st_Y == 0){
        analogWrite(pin_Y_W_1,255);
        analogWrite(pin_Y_W_2,0);
        analogWrite(pin_Y_W_2_1,255);
        analogWrite(pin_Y_W_2_2,0);
        sw_st_Y = digitalRead(pin_Y_R);
        if(sw_st_Y == 1){
            break;
          }
          if(digitalRead(L_L)){
            break;
          }
      }
      analogWrite(pin_Y_W_1,0);
      analogWrite(pin_Y_W_2,0);
      analogWrite(pin_Y_W_2_1,0);
      analogWrite(pin_Y_W_2_2,0);
    }
  }

  while(sw_st_T == 1){
      Serial.println("koko");
    sw_st_T = digitalRead(pin_T_R);
    if(sw_st_T == 0){
      Serial.println("push");
      while(sw_st_T == 0){
        analogWrite(pin_T_W_1,255);
        analogWrite(pin_T_W_2,0);

        sw_st_T = digitalRead(pin_Y_R);
        if(sw_st_T == 1){
            break;
          }
          if(digitalRead(O_L)){
            break;
          }
      }
      analogWrite(pin_T_W_1,0);
      analogWrite(pin_T_W_2,0);
    }
  }
  
  while(pin_O_R == 1){
    sw_st_O = digitalRead(pin_O_R);
    if(sw_st_O == 0){

      Serial.println("push");

      //armopen

      myservo.write(90);
      
      analogWrite(pin_O_W_1,255);
      analogWrite(pin_O_W_2,0);
      
      delay(O_SEC);

      analogWrite(pin_O_W_1,0);
      analogWrite(pin_O_W_2,0);

      //armclose
      myservo.write(1);

      delay(3000);
      
      while(!digitalRead(O_L)){
        analogWrite(pin_O_W_1,0);
        analogWrite(pin_O_W_2,255);
      }

      analogWrite(pin_O_W_1,0);
      analogWrite(pin_O_W_2,0);
    }
  }
  Serial.println("notpush");  
}

  void back(){
    while(!digitalRead(R_L)){
        analogWrite(pin_Y_W_1,0);
        analogWrite(pin_Y_W_2,255);
        analogWrite(pin_Y_W_2_1,0);
        analogWrite(pin_Y_W_2_2,255);
    }
    while(!digitalRead(F_L)){
        analogWrite(pin_T_W_1,0);
        analogWrite(pin_T_W_2,255);
    }
  }
