#ifndef FAULT_MANAGER_H
#define FAULT_MANAGER_H

#include "sensor_manager.h"

typedef enum
{
    CONTROLLER_RUNNING,// operates normally
    CONTROLLER_FAULT// requests safe shutdown
}ControllerState;

ControllerState fault_management_evaluate(Sensor sensors[],int count, int *faulty_sensor_id);

#endif