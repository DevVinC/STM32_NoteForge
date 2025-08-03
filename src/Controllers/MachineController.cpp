#include "MachineController.h"

MachineController::MachineController()
{
    
}

void MachineController::initialize() {

}

void MachineController::startUp() {
    axisCtrlX.initialize();
    axisCtrlY.initialize();
}

void MachineController::update(float dt) {
    axisCtrlX.update(dt);
    axisCtrlY.update(dt);
}

void MachineController::shutdown() {

}

void MachineController::receiveInstruction() {

}

void MachineController::setStatusUpdate() {

////////////////////////////////   
// FOR X AXIS
////////////////////////////////
 
    // Basic informations (X)
    Serial.print(">tar_pos_x:");
    Serial.println(axisCtrlX.getTargetPosition());
    Serial.print(">cur_pos_x:");
    Serial.println(axisCtrlX.getPosition());
    Serial.print(">tar_vel_x:");
    Serial.println(axisCtrlX.getTargetVelocity(), 5);
    Serial.print(">cur_vel_x:");
    Serial.println(axisCtrlX.getVelocity(), 5);

    // Velocity PID gain parameters (X)
    Serial.print(">vel_kp_x:");
    Serial.println(axisCtrlX.velocityPid.Kp, 5);
    Serial.print(">vel_ki_x:");
    Serial.println(axisCtrlX.velocityPid.Ki, 5);
    Serial.print(">vel_kd_x");
    Serial.println(axisCtrlX.velocityPid.Kd, 5);

    // Velocity PID inner variables (X)
    Serial.print(">vel_dp_x:");
    Serial.println(axisCtrlX.velocityPid.Dp, 5);
    Serial.print(">vel_di_x:");
    Serial.println(axisCtrlX.velocityPid.Di, 5);
    Serial.print(">vel_dd_x");
    Serial.println(axisCtrlX.velocityPid.Dd, 5);

    // Output Power (X)
    Serial.print(">pwm_x:");
    Serial.println(axisCtrlX.velocityPid.getOutput());
    Serial.print(">act_pwm_x:");
    Serial.println(axisCtrlX.motor.getCurrentPower());

//////////////////////////////
// FOR Y AXIS
//////////////////////////////

    // Basic informations (Y)
    Serial.print(">tar_pos_y:");
    Serial.println(axisCtrlY.getTargetPosition());
    Serial.print(">cur_pos_y:");
    Serial.println(axisCtrlY.getPosition());
    Serial.print(">tar_vel_y:");
    Serial.println(axisCtrlY.getTargetVelocity());
    Serial.print(">cur_vel_y:");
    Serial.println(axisCtrlY.getVelocity());

    // Velocity PID gain parameters (Y)
    Serial.print(">vel_kp_y:");
    Serial.println(axisCtrlY.velocityPid.Kp, 5);
    Serial.print(">vel_ki_y:");
    Serial.println(axisCtrlY.velocityPid.Ki, 5);
    Serial.print(">vel_kd_y");
    Serial.println(axisCtrlY.velocityPid.Kd, 5);

    // Velocity PID inner variables (Y)
    Serial.print(">vel_dp_y:");
    Serial.println(axisCtrlY.velocityPid.Dp, 5);
    Serial.print(">vel_di_y:");
    Serial.println(axisCtrlY.velocityPid.Di, 5);
    Serial.print(">vel_dd_y");
    Serial.println(axisCtrlY.velocityPid.Dd, 5);

    // Output Power (Y)
    Serial.print(">pwm_y:");
    Serial.println(axisCtrlY.velocityPid.getOutput());
    Serial.print(">act_pwm_y:");
    Serial.println(axisCtrlY.motor.getCurrentPower());
}

void MachineController::moveTo(float x, float y) {
    
}

void MachineController::setControl(CtrlMode mode) {
    // switch (mode) {
    //     case CtrlMode::Increments:

    
    // }
}

void MachineController::setFlowRate(float speed) {
    
}

void MachineController::doPOST() {
    // Show device name
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("NoteForge");
    display.display();

    // Play boot sequence
    buzzer.play();
    delay(200);
    buzzer.stop();
    delay(200);
    buzzer.play();
    delay(200);
    buzzer.stop();

    // Pause
    delay(2000);
}

void MachineController::findHomePosition() {

}
