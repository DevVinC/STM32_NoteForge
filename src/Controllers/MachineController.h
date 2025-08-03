#include <Arduino.h>
#include "Controllers/GCodeProcessor.h"
#include "PID/PIDController.h"
#include "Controllers/SingleAxisController.h"
#include "Devices/ACS712T.h"
#include "Devices/Display.h"
#include "Devices/Buzzer.h"
#include "WireConfig.h"

class MachineController {
public:
    enum CtrlMode {
        Positional,
        Velocity,
        Increments
    };

    enum Status {
        Idle,
        Printing,
        Stopping,
        Suspended
    };

    MachineController();

    void initialize();
    
    void startUp();
    void update(float dt);
    void shutdown();

    void receiveInstruction();
    void setStatusUpdate();

    void setControl(CtrlMode mode);
    void setParameters(float x, float y);
    void reset();

    void moveTo(float x, float y);
    void setFlowRate(float speed);
    void findHomePosition();

    void doPOST();
    void emergencyStop();

private:
    SingleAxisController axisCtrlX;
    SingleAxisController axisCtrlY;
    ACS712T currentSensor;
    Display display;
    Buzzer buzzer;

    friend class GCodeProcessor;
};