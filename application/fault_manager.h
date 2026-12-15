#ifndef FAULT_MANAGER_H
#define FAULT_MANAGER_H

#include "sensor_manager.h"

typedef enum
{
    CONTROLLER_RUNNING,// operates normally
    CONTROLLER_FAULT// requests safe shutdown
}ControllerState;

typedef enum{
    EVENT_NONE,
    EVENT_FAULT_DETECTED,
    EVENT_RECOVERY_REQUESTED,
    EVENT_RECOVERY_ACCEPTED,
    EVENT_RECOVERY_REJECTED
}ControllerEvent;

ControllerState fault_management_evaluate(Sensor sensors[],int count, int *faulty_sensor_id);
ControllerState controller_state_update(ControllerState current_state, ControllerEvent event);
#endif