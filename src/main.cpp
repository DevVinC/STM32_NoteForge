#include <Arduino.h>

#include "Controllers/SingleAxisController.h"
#include "WireConfig.h"
#include "Devices/Display.h"
// #include "Devices/ACS712T.h"


// Display display(SDA_PIN, SCL_PIN);

// ACS712T acs712t(PIN_CURRENT_SENSOR);

SingleAxisController axisCtrlX(
    DCMotor(PIN_MOTOR_1A, PIN_MOTOR_1B, PIN_MOTOR_PWM_1),
    Encoder(PIN_ENCODER_1A, PIN_ENCODER_1B),
    PositionalPID(0.005f, 0.f, 0.f),
    VelocityPID(1.0f, 0.08f, 1.f),
    PositionVerifier(5, 50)
);

SingleAxisController axisCtrlY(
    DCMotor(PIN_MOTOR_2A, PIN_MOTOR_2B, PIN_MOTOR_PWM_2),  
    Encoder(PIN_ENCODER_2A, PIN_ENCODER_2B),
    PositionalPID(0.005f, 0.f, 0.f), 
    VelocityPID(1.0f, 0.08f, 1.f), // 1.0, 0.08, 1.f
    PositionVerifier(5, 50)
);

bool isAxisXOverLoaded = 0;

void onCurrentLimit(float current) {
    isAxisXOverLoaded = true;
    axisCtrlX.active = false;
    Serial.println("[Axis-X] Current Overload!");
}

void onTargetVerifiedX(long position, unsigned long timeElapsed) {
    long error = axisCtrlY.getTargetPosition() - position;
    Serial.println("[X] Error= " + String(error) + ", elapsed=" + String(timeElapsed));
}

void onTargetVerifiedY(long position, unsigned long timeElapsed) {
    long error = axisCtrlY.getTargetPosition() - position;
    Serial.println("[Y] Error= " + String(error) + ", elapsed=" + String(timeElapsed));
}

void serialDumpValues();
void processCommand(String command);

unsigned long previousTime = 0;
unsigned long currentTime = 0;  
unsigned long deltaTime = 0;

// sin generator
const float amplitude = 15.0;  // Half the range (30 / 2)
const float offset = 15.0;     // Offset to make it range from 0 to 30
const float frequency = 0.2;   // Frequency for a 5-second period (1 / 5)

void setup() {
    Serial.begin(460800);

    // display.initialize();

    // display.clearDisplay();
    // display.setTextSize(2); 
    // display.setCursor(0, 0);
    // display.print("*NoteForge!");

    // acs712t.initialize();
    // acs712t.setCurrentLimit(0.5);
    // acs712t.connect(onCurrentLimit);

    axisCtrlX.initialize();
    axisCtrlY.initialize();

    axisCtrlX.verifier.connect(&onTargetVerifiedX);
    axisCtrlY.verifier.connect(&onTargetVerifiedX);

    axisCtrlY.controlMode = POS_CTRL_MODE;
    axisCtrlX.controlMode = POS_CTRL_MODE;

    Serial.println("Hello NoteForge v1.0!");
} 

void loop() {
    currentTime = millis();
    deltaTime = currentTime - previousTime;
  
    // unsigned long currentMillis = millis();
    // float t = (currentMillis % 5000) / 1000.0; // Time in seconds (modulo 5 seconds)

    // // Calculate the sine value
    // float value = amplitude * sin(2 * PI * frequency * t) + offset;

    // axisCtrlY.setTargetVelocity(value);

    // [Axis-Y Velocity Test]
    // const long interval2 = 3000;
    // static long timerPrevTime2 = 0;
    // static int state2 = 0;

    // if (currentTime - timerPrevTime2 >= interval2) {
    //     timerPrevTime2 = currentTime; 

    //     switch (++state2 % 9) {
    //         case 0:
    //             Serial.println("[0] Velocity set to 5");
    //             axisCtrlY.setTargetVelocity(5);
    //             break;

    //         case 1:
    //             Serial.println("[1] Velocity set to 10");
    //             axisCtrlY.setTargetVelocity(10);
    //             break;

    //         case 2:
    //             Serial.println("[2] Velocity set to 20");
    //             axisCtrlY.setTargetVelocity(20);
    //             break;

    //         case 3:
    //             Serial.println("[3] Velocity set to 30");
    //             axisCtrlY.setTargetVelocity(30);
    //             break;

    //     // Jump tests

    //         case 4:
    //             Serial.println("[4] Velocity set to 0");
    //             axisCtrlY.setTargetVelocity(0);
    //             break;

    //         case 5:
    //             Serial.println("[5] Velocity set to 10");
    //             axisCtrlY.setTargetVelocity(10);
    //             break;

    //         case 6:
    //             Serial.println("[6] Velocity set to 0");
    //             axisCtrlY.setTargetVelocity(0);
    //             break;

    //         case 7:
    //             Serial.println("[7] Velocity set to 30");
    //             axisCtrlY.setTargetVelocity(30);
    //             break;

    //     // Reset
    //         case 8:
    //             Serial.println("[8] Velocity set to 0");
    //             axisCtrlY.setTargetVelocity(0);
    //             break;
    //     }
    // }

    // Check if there are any incoming bytes
    if (Serial.available() > 0) {
        String command = Serial.readStringUntil('\n');
        processCommand(command);
    }

    Serial.print(">DT:");
    Serial.println(deltaTime);

    // Update current sensor
    // acs712t.update();

    // Update both axis controllers
    axisCtrlX.update(deltaTime);
    axisCtrlY.update(deltaTime);

    serialDumpValues();

    delay(1);

    previousTime = currentTime;
}

void serialDumpValues() {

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

    // Positional PID gain parameters (X)
    Serial.print(">pos_kp_x:");
    Serial.println(axisCtrlX.positionalPid.Kp, 5);
    Serial.print(">pos_ki_x:");
    Serial.println(axisCtrlX.positionalPid.Ki, 5);
    Serial.print(">pos_kd_x");
    Serial.println(axisCtrlX.positionalPid.Kd, 5);

    // Positional PID inner variables (X)
    Serial.print(">pos_dp_x:");
    Serial.println(axisCtrlX.positionalPid.Dp, 5);
    Serial.print(">pos_di_x:");
    Serial.println(axisCtrlX.positionalPid.Di, 5);
    Serial.print(">pos_dd_x");
    Serial.println(axisCtrlX.positionalPid.Dd, 5);
    

    // Output Power (X)
    Serial.print(">pwm_x:");
    Serial.println(axisCtrlX.velocityPid.getOutput());
    Serial.print(">act_pwm_x:");
    Serial.println(axisCtrlX.motor.getCurrentPower());

//////////////////////////////
// FOR Y AXIS
//////////////////////////////

    // // Basic informations (Y)
    // Serial.print(">tar_pos_y:");
    // Serial.println(axisCtrlY.getTargetPosition());
    // Serial.print(">cur_pos_y:");
    // Serial.println(axisCtrlY.getPosition());
    // Serial.print(">tar_vel_y:");
    // Serial.println(axisCtrlY.getTargetVelocity());
    // Serial.print(">cur_vel_y:");
    // Serial.println(axisCtrlY.getVelocity());

    // // Velocity PID gain parameters (Y)
    // Serial.print(">vel_kp_y:");
    // Serial.println(axisCtrlY.velocityPid.Kp, 5);
    // Serial.print(">vel_ki_y:");
    // Serial.println(axisCtrlY.velocityPid.Ki, 5);
    // Serial.print(">vel_kd_y:");
    // Serial.println(axisCtrlY.velocityPid.Kd, 5);

    // // Velocity PID inner variables (Y)
    // Serial.print(">vel_dp_y:");
    // Serial.println(axisCtrlY.velocityPid.Dp, 5);
    // Serial.print(">vel_di_y:");
    // Serial.println(axisCtrlY.velocityPid.Di, 5);
    // Serial.print(">vel_dd_y:");
    // Serial.println(axisCtrlY.velocityPid.Dd, 5);

    // // Positional PID gain parameters (Y)
    // Serial.print(">pos_kp_y:");
    // Serial.println(axisCtrlY.positionalPid.Kp, 5);
    // Serial.print(">pos_ki_y:");
    // Serial.println(axisCtrlY.positionalPid.Ki, 5);
    // Serial.print(">pos_kd_y:");
    // Serial.println(axisCtrlY.positionalPid.Kd, 5);

    // // Positional PID inner variables (Y)
    // Serial.print(">pos_dp_y:");
    // Serial.println(axisCtrlY.positionalPid.Dp, 5);
    // Serial.print(">pos_di_y:");
    // Serial.println(axisCtrlY.positionalPid.Di, 5);
    // Serial.print(">pos_dd_y:");
    // Serial.println(axisCtrlY.positionalPid.Dd, 5);

    // // Output Power (Y)
    // Serial.print(">pwm_raw_y:");
    // Serial.println(axisCtrlY.velocityPid.output);
    // Serial.print(">pwm_y:");
    // Serial.println(axisCtrlY.velocityPid.getOutput());
    // Serial.print(">act_pwm_y:");
    // Serial.println(axisCtrlY.motor.getCurrentPower());
}

void processCommand(String command) {
    char prefix = command.charAt(0); // Get the first character (the prefix)
    float value = command.substring(1).toFloat(); // Get the rest of the string as a float

    static bool axisFlag = 1; // 0 for X, 1 for Y
    static bool pidFlag = 1; // 0 for pos 1 for vel


    // assign designated pid object
    PIDController* pid;

    if (prefix == 'p' || prefix == 'i' || prefix == 'd') {
        if (axisFlag) {
            if (pidFlag) {
                pid = &axisCtrlY.positionalPid;
                Serial.print("[POS_PID_Y]");
            } else {
                pid = &axisCtrlY.velocityPid;
                Serial.print("[VEL_PID_Y] ");
            }
        } else {
            if (pidFlag) {
                pid = &axisCtrlX.positionalPid;
                Serial.print("[POS_PID_X]");
            } else {
                pid = &axisCtrlX.velocityPid;
                Serial.print("[VEL_PID_X]");         
            }
        }
    }

    switch (prefix) {
        case 'x':
            Serial.println("Now controlling X-axis");
            axisFlag = 0;
            break;

        case 'y':
            Serial.println("Now controlling Y-axis");
            axisFlag = 1;
            break;

        case 'q':
            Serial.println("Tuning Velocity PID");
            pidFlag = 0;
            break;

        case 'w':
            Serial.println("Tuning Positional PID");
            pidFlag = 1;
            break;

        case 'p':
            pid->Kp = value;
            Serial.print("Proportional gain set to: ");
            Serial.println(value);
            break;

        case 'i':
            pid->Ki = value;
            Serial.print("Integral gain set to: ");
            Serial.println(value);
            break;

        case 'd':
            pid->Kd = value;
            Serial.print("Derivative gain set to: ");
            Serial.println(value);
            break;

        case 't':
            if (axisFlag) {
                if (axisCtrlY.controlMode) {
                    axisCtrlY.setTargetVelocity(value);
                    Serial.println("[Y-Axis] Target velocity set to: " + String(value));
                }
                else {
                    axisCtrlY.setTargetPosition(value);
                    Serial.println("[Y-Axis] Target position set to: " + String(value));
                }
            }
            else {
                if (axisCtrlX.controlMode) {
                    axisCtrlX.setTargetVelocity(value);
                    Serial.println("[X-Axis] Target velocity set to: " + String(value));
                }
                else {
                    axisCtrlX.setTargetPosition(value);
                    Serial.println("[X-Axis] Target position set to: " + String(value));
                }
            }
            break;            

        case 'm':
            if (axisFlag) {
                if (axisCtrlY.controlMode) {
                    axisCtrlY.controlMode = POS_CTRL_MODE;
                    Serial.println("[Y-Axis] Control Mode switched to Position");
                }
                else {
                    axisCtrlY.controlMode = VEL_CTRL_MODE;
                    Serial.println("[Y-Axis] Control Mode switched to Velocity");
                }
            }
            else {
                if (axisCtrlX.controlMode) {
                    axisCtrlX.controlMode = POS_CTRL_MODE;
                    Serial.println("[X-Axis] Control Mode switched to Position");
                }
                else {
                    axisCtrlX.controlMode = VEL_CTRL_MODE;
                    Serial.println("[X-Axis] Control Mode switched to Velocity");
                }
            }    
            break;

        default:
            Serial.println("Unknown command");
            break;
    }
}