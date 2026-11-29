#include "robot-config.h"
#include "vex.h"
#include "PID.h"
#include "lift.h"
#include "util.h"
#include "autons.h"

using namespace vex;

drive Chassis(3.25, 1.0, leftDrive, rightDrive, PORT1);
//Chassis.driveDistance(24);  //drive command
//Chassis.turnAngle(90);      //turn command
void rightAuton() {
  /*start infront of the toggle
  toggle at the beggining
  score yellow in alliance
  */
  spinDT(50);


  wait(400,msec);
  stopDT();
  spinLeftDT(30);
  spinRightDT(-30);
  wait(850,msec);
  stopDT();
  spinDT(70);
  wait(500,msec);
  stopDT();
  spinDT(-50);
  wait(400,msec);
  stopDT();
  spinDT(70);
  wait(600,msec);
  stopDT();
  spinDT(-50);
  wait(400,msec);
  stopDT();
}

void leftAuton() {
  
  
  //Use functions to create an auton for the left side of the field

}

void skillsAuton() {
  
  //Use functions to create a programming skills routine
  
}