#ifndef LOGGER_H
#define LOGGER_H

#include "sensor_manager.h"
#include "fault_manager.h"

typedef struct 

{
 int sensor_id;
 SensorStatus sensor_status;
 ControllerEvent event_type;   /* data */
}LogEntry;


void logger_record(LogEntry entry);





#endif