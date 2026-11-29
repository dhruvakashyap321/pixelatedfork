// src/robot-config.cpp
#include "robot-config.h"

using namespace vex;

//Configuration!

/* 
 * Reminders: 
 * Make sure that all your ports are different and correct! 
 * Make sure all of your motor + piston names are different and not confusing.
 * If it seems like some of your motors are running against eachother in the drivetrain, try switching around the true/false 
*/

//DON'T CHANGE THE NAMES OF THE MOTORS OR SENSORS. Changing the ports to reflect your robot is ok.

brain Brain;
controller Controller(controllerType::primary);
motor LB(PORT4, ratio6_1, true); //Left Back Motor
motor LF(PORT7, ratio6_1, true); //Left Front Motor
motor RB(PORT3, ratio6_1, false); //Right Back Motor
motor RF(PORT5, ratio6_1, false); //Right Front Motor


motor_group leftDrive(LF, LB);
motor_group rightDrive(RF, RB);

motor Lift1(PORT8, gearSetting::ratio18_1, true); //Lift motor
motor Lift2(PORT2, gearSetting::ratio18_1, true); //Lift motor

digital_out DoubleActingPiston(Brain.ThreeWirePort.A);

motor clawMotor(PORT20, ratio18_1, false); //Claw + flex wheel motor. Flip false->true if it closes/opens backwards

inertial InertialSensor(PORT1);

optical OpticalSensor(PORT21);

void vexcodeInit() {
  InertialSensor.calibrate();
  DoubleActingPiston.set(false); // retracted
  clawMotor.setStopping(hold); // keep the claw gripping when the motor stops
  while (InertialSensor.isCalibrating()) {
    task::sleep(100);
  }
  Controller.rumble("...");
}