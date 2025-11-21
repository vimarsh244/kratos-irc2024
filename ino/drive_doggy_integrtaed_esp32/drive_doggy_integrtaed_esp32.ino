#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'
#define CIRCLE 'C'
#define CROSS 'X'
#define TRIANGLE 'T'
#define SQUARE 'S'
#define START 'A'
#define PAUSE 'P'

#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#include <Cytron_SmartDriveDuo.h>

BluetoothSerial SerialBT;

#include <ArduinoHardware.h>
#include <geometry_msgs/Point.h>

#include <ros.h>

ros::NodeHandle nh;

int speed = 30;

#define IN1 4
#define BAUDRATE 115200
Cytron_SmartDriveDuo smartDriveDuo30(SERIAL_SIMPLIFIED, IN1, BAUDRATE);
float right_wheel = 0;
float left_wheel = 0;
float linear = 0;
float angular = 0;

int mode = 0;
#define PIN_SWITCH 34
// mode 1 is doggy controller
// mode 0 should be rosserial


#include <Servo.h>
Servo s1;
Servo s2;

/*
Go to Sketch > Include Library > Manage Libraries…
Search for ServoESP32.
Select version 1.0.3 (at the moment there are some issues with version 1.1.0, and 1.1.1).
Install the library.

*/

#define servo1pin 9
#define servo2pin 8

// ROS related setup>
geometry_msgs::Point vels;
ros::Publisher pub1("feedback", &vels);
int servo_x = 90, servo_y = 90;
void callback2(const geometry_msgs::Point& msg2){
  servo_x=msg2.x;
  servo_y=msg2.y;
  if(servo_x!=0){
    s1.write(90+servo_x*45);
    // delay(200);
    // s1.write(90);
  }
  if(servo_y!=0){
    s2.write(90+servo_y*25);
    // delay(200);
    // s2.write(90);
    
    }
}

ros::Subscriber<geometry_msgs::Point> sub2("/cam_gimble",&callback2);

void callback(const geometry_msgs::Point& msg) {


  right_wheel = msg.x;
  left_wheel = msg.z;
  vels.x = right_wheel;
  vels.y = left_wheel;
  pub1.publish(&vels);
}

ros::Subscriber<geometry_msgs::Point> sub("/rover", &callback);


void setup() {

  pinMode(PIN_SWITCH, INPUT);
  if (digitalRead(PIN_SWITCH) == HIGH)
    mode = 1;
  if (mode == 1) {
    // SerialBT.begin(9600);  // Set the baud rate for serial communication
    const char *pin = "6969";

      // SerialBT.setPin(pin);

    SerialBT.begin("KratosFTW (ESP32)");  //Bluetooth device name

  }
  if (mode == 0) {

    s1.attach(servo1pin);
    s2.attach(servo2pin);
    s1.write(90);
    s2.write(90);

    nh.initNode();
    nh.subscribe(sub);
    nh.subscribe(sub2);
    nh.advertise(pub1);

  }
  // Initialize any other necessary setup code here
}
void loop() {
  if (mode == 1) {
    if (SerialBT.available()) {
      char command = SerialBT.read();
      executeCommand(command);
    }
  }
  if(mode == 0){
    smartDriveDuo30.control(left_wheel,right_wheel);
    nh.spinOnce();
  }
  // Continue with other tasks in your main loop
}
void executeCommand(char command) {
  if (speed > 100)
    speed = 100;
  if (speed < 10)
    speed = 10;
  switch (command) {
    case FORWARD:
      right_wheel = speed;
      left_wheel = speed;
      // Perform action for moving forward
      break;
    case BACKWARD:
      right_wheel = -speed;
      left_wheel = -speed;
      // Perform action for moving backward
      break;
    case LEFT:
      right_wheel = -speed;  //JUGAD
      left_wheel = speed;
      // Perform action for turning left
      break;
    case RIGHT:
      right_wheel = speed;
      left_wheel = -speed;
      // Perform action for turning right
      break;
    case CIRCLE:
      // Perform action for circle
      break;
    case CROSS:
      speed -= 10;
      // Perform action for immediate stop or crossing
      break;
    case TRIANGLE:
      speed += 10;
      // Perform action for toggling a state (e.g., LED on/off)
      break;
    case SQUARE:
      // Perform action for retrieving and sending status information
      break;
    case START:

      // Perform action for starting a process or operation
      break;
    case PAUSE:
      // Perform action for pausing a process or operation
      right_wheel = 0;
      left_wheel = 0;
      break;
    default:
      // Invalid command received
      break;
  }

  smartDriveDuo30.control(right_wheel, left_wheel);
}