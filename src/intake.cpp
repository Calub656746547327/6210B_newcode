#include "devices.hpp"
#include "intake.hpp"
#include <cmath>

void intakeSpeed(int speed){
    intake.move(speed*1.27);
    
}

void clawSpeed(int speed){
    claw.move(speed*1.27);
}
    void clawrotate(int speed){
    clawrot.move(speed*1.27);
}


void liftSpeed(int speed){
    // PROS motor.move() expects power in the -127..127 range.
    if (speed > 127) speed = 127;
    if (speed < -127) speed = -127;
    liftL.move(-speed);
    liftR.move(speed);
} 

namespace {
constexpr double liftStateTargets[] = {
    0.0, 410.0, 710.0, 1010.0, 1310.0, 1610.0,
    1910.0, 2210.0, 2510.0, 2810.0, 3310.0
};
constexpr int liftStateCount = sizeof(liftStateTargets) / sizeof(liftStateTargets[0]);
constexpr int liftMoveVelocity = 600;
int currentLiftState = 0;

void waitForClawRotate(double target) {
    const uint32_t start = pros::millis();
    while (std::abs(clawrot.get_position() - target) > 10.0 &&
           pros::millis() - start < 2000) {
        pros::delay(10);
    }
}

void waitForLift(double target) {
    const uint32_t start = pros::millis();
    while ((std::abs(liftL.get_position() + target) > 10.0 ||
            std::abs(liftR.get_position() - target) > 10.0) &&
           pros::millis() - start < 4000) {
        pros::delay(10);
    }
}
}

void liftChangeState(int direction) {
    // Update the goal immediately, even while the lift is moving. Repeated
    // presses therefore replace the motor target instead of stopping at each
    // intermediate preset.
    const bool wasPastZero = currentLiftState > 0;

    if (direction > 0 && currentLiftState < liftStateCount - 1) {
        ++currentLiftState;
    } else if (direction < 0 && currentLiftState > 0) {
        --currentLiftState;
    } else {
        return;
    }

    if (currentLiftState == 0) {
        clawRotateToState(0);
        pros::delay(150);
    } else if (wasPastZero != (currentLiftState > 0)) {
        clawRotateToState(1);
    }

    const double target = liftStateTargets[currentLiftState];
    liftL.move_absolute(-target, liftMoveVelocity);
    liftR.move_absolute(target, liftMoveVelocity);
}

void liftSnapToNearestState(int direction) {
    if (direction == 0) {
        return;
    }

    liftSpeed(0);
    pros::delay(200);

    const double currentPosition = (-liftL.get_position() + liftR.get_position()) / 2.0;
    int selectedState = currentLiftState;
    if (direction > 0) {
        selectedState = liftStateCount - 1;
        for (int i = 0; i < liftStateCount; ++i) {
            if (liftStateTargets[i] > currentPosition + 10.0) {
                selectedState = i;
                break;
            }
        }
    } else {
        selectedState = 0;
        for (int i = liftStateCount - 1; i >= 0; --i) {
            if (liftStateTargets[i] < currentPosition - 10.0) {
                selectedState = i;
                break;
            }
        }
    }

    const bool wasPastZero = currentLiftState > 0;
    currentLiftState = selectedState;

    if (currentLiftState == 0 && wasPastZero) {
        clawRotateToState(0);
        pros::delay(1);
    }

    const double target = liftStateTargets[currentLiftState];
    liftL.move_absolute(-target, liftMoveVelocity);
    liftR.move_absolute(target, liftMoveVelocity);
}

void clawRotateToState(int state, int velocity) {
    constexpr double statePositions[] = {0.0, 290.0, 440.0};
    constexpr int stateCount = sizeof(statePositions) / sizeof(statePositions[0]);

    if (state < 0 || state >= stateCount) {
        return;
    }

    clawrot.move_absolute(statePositions[state], velocity);
}

int getNearestLiftState(double currentPosition) {
    int bestState = 0;
    double bestDistance = 1000000.0;
    for (int i = 0; i < liftStateCount; ++i) {
        double dist = std::abs(liftStateTargets[i] - currentPosition);
        if (dist < bestDistance) {
            bestDistance = dist;
            bestState = i;
        }
    }
    return bestState;
}

void moveLiftToNearestState() {
    double currentPos = (-liftL.get_position() + liftR.get_position()) / 2.0;
    int nearestState = getNearestLiftState(currentPos);
    currentLiftState = nearestState;
    const double target = liftStateTargets[currentLiftState];
    liftL.move_absolute(-target, liftMoveVelocity);
    liftR.move_absolute(target, liftMoveVelocity);
}

void liftDropAndRecover() {
    // Restore the original B sequence, including its lift movement.
    liftChangeState(-2);
    pros::delay(100);
    clawSpeed(-127);

    if (currentLiftState < liftStateCount - 1) {
        ++currentLiftState;
        const double target = liftStateTargets[currentLiftState];
        liftL.move_absolute(-target, liftMoveVelocity);
        liftR.move_absolute(target, liftMoveVelocity);
        waitForLift(target);
    }

    if (currentLiftState < liftStateCount - 11) {
        ++currentLiftState;
        const double target = liftStateTargets[currentLiftState];
        liftL.move_absolute(-target, liftMoveVelocity);
        liftR.move_absolute(target, liftMoveVelocity);
        waitForLift(target);
    }

    liftChangeState(2);
    
    clawRotateToState(2, 600);
    pros::delay(400);
    clawRotateToState(1, 600);
    clawSpeed(0);
}




