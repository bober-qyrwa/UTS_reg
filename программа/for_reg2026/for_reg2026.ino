#include <Servo.h>
Servo marker_rotate;


//Stepper motor pins
#define stepper_dir 11
#define stepper_step 10
#define stepper_enable 9

//Servo pin
#define servo_pin 6

//Task_button
#define task_pin 8

//Enter button
#define enter_pin 7

//Line sensor
#define sensor_pin 5

//Work diod
#define work_pin 4
//Constants
float mm_per_step = 0.377;
int press_count = 0;
bool flag_diod = false;
bool task_start = false;
float current_x = 0;
void setup() {
  pinMode(sensor_pin,INPUT);
  pinMode(enter_pin,INPUT);
  pinMode(task_pin,INPUT);
  
  pinMode(stepper_enable,OUTPUT);
  pinMode(stepper_step,OUTPUT);
  pinMode(stepper_dir,OUTPUT);

  pinMode(work_pin,OUTPUT);
  marker_rotate.attach(servo_pin);
  marker_rotate.write(90);
}


void line_by_lenght(int lenght){
  digitalWrite(stepper_enable,1);
  digitalWrite(stepper_dir,1);
  current_x += lenght;
  marker_rotate.write(0);
  int count_steps = (int)(lenght/mm_per_step);
  for(int i=0;i<count_steps;i++){
    digitalWrite(stepper_step,1);
    delayMicroseconds(200);
    digitalWrite(stepper_step,0);
    delayMicroseconds(200);
    }
  marker_rotate.write(90);
  digitalWrite(stepper_enable,0);
  digitalWrite(stepper_dir,0);
  }

void dot(){
  marker_rotate.write(0);
  delay(1500);
  marker_rotate.write(90);
  delay(1500);
  }

void go_to_target_x(int target_x){
  digitalWrite(stepper_enable,1);
  digitalWrite(stepper_dir,1);
  float lenght = target_x - current_x;
  int count_steps = (int)(lenght/mm_per_step);
  for(int i=0;i<count_steps;i++){
    digitalWrite(stepper_step,1);
    delayMicroseconds(200);
    digitalWrite(stepper_step,0);
    delayMicroseconds(200);
    }
   digitalWrite(stepper_enable,0);
  digitalWrite(stepper_dir,0);
  }


void task_1(){}
void task_2(){}
void task_3(){}
void task_4(){}
void task_5(){}
void task_6(){}


void loop() {
  if(digitalRead(task_pin)){
    press_count+=1;
    }
  if(digitalRead(enter_pin)){
    flag_diod = true;
    }
  if(flag_diod){
    for(int i=0;i<press_count;i++){
      digitalWrite(work_pin,1);
      delay(500);
      digitalWrite(work_pin,0);
      delay(100);
      delay(1000);
      if(digitalRead(enter_pin)){
        task_start = true;
        flag_diod = false;
        }
      }
  }
  if(task_start){
    switch(press_count){
      case 1:
        task_1();
        break;
       case 2:
        task_2();
        break;
       case 3:
        task_3();
        break;
       case 4:
        task_4();
        break;
       case 5:
        task_5();
        break;
       case 6:
        task_6();
        break;
    }
  }
}
