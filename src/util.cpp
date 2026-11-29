#include "util.h"
#include "robot-config.h"
#include "vex.h"

using namespace vex;

double inchesToDegrees(double inches, double gearRatio, double wheelDiameter) {
    return ((inches / (M_PI * wheelDiameter)) * 360 * gearRatio);
}

double degreesToInches(double deg, double gearRatio, double wheelDiameter) {
    return ((deg / (360 * gearRatio)) * (M_PI * wheelDiameter));
}

void setDTPosition(double inches, double gearRatio, double wheelDiameer) {

    double deg = inchesToDegrees(inches, gearRatio, wheelDiameer);

    leftDrive.setPosition(deg, degrees);
    rightDrive.setPosition(deg, degrees);
}

void stopDT() {
    leftDrive.stop(brake);
    rightDrive.stop(brake);
}


void spinRightDT(double velocity) {
    rightDrive.spin(forward, velocity, percent);
}

void spinLeftDT(double velocity) {
    leftDrive.spin(forward, velocity, percent);
}

void spinDT(double velocity) {
    spinRightDT(velocity);
    spinLeftDT(velocity);
}

void spinDTPosition(double rpmVelocity, double targetInches, double gearRatio, double wheelDiameter){

    setDTPosition(0, gearRatio, wheelDiameter);
    double targetDegrees = inchesToDegrees(targetInches, gearRatio, wheelDiameter);

    leftDrive.spinToPosition(targetDegrees, degrees, rpmVelocity, rpm, false);
    rightDrive.spinToPosition(targetDegrees, degrees, rpmVelocity, rpm, true);
}

void turnForTime(double velocity, double time) {
    spinRightDT(-velocity);
    spinLeftDT(velocity);
    wait(time, msec);
    stopDT();
} 

void liftArm(double seconds){
    Lift1.spin(forward, 50, percent);
    wait(seconds, sec);
    Lift1.stop(brake);

}
// ========== CLAW (motor) ========== //
// One motor does everything (claw + flex wheels).
//  - HOLD L1: spins inward at full speed (closes the claw, then keeps spinning the flex wheels)
//  - RELEASE L1: stops and holds position so the claw keeps its grip
//  - PRESS L2: opens the claw fully
const double CLAW_SPEED_PERCENT = 100;   // 100 = full speed
const double CLAW_OPEN_DEGREES  = 360;   // how far the motor turns backwards to open fully (tune on the robot)

// Spin inward (close the claw / spin the flex wheels in)
void clawSpinIn() {
    clawMotor.spin(forward, CLAW_SPEED_PERCENT, percent);
}

// Stop and hold position
void clawStop() {
    clawMotor.stop(hold);
}

// Open the claw fully (does not make the rest of the code wait)
void openClawFully() {
    clawMotor.spinFor(reverse, CLAW_OPEN_DEGREES, degrees, CLAW_SPEED_PERCENT, velocityUnits::pct, false);
}
