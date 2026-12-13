#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "sensor_monitor.h"
typedef struct 
{
    int sensor_id;
    float value;
    
   SensorStatus status;
    /* data */
}Sensor;

void sensor_manager_update(Sensor sensors[], int count);








#endif
