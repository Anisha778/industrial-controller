#include <stdio.h>
#include "logger.h"

const char *sensor_status_to_string(SensorStatus status)
{
    switch (status)
    {
        case SENSOR_NORMAL:
            return "SENSOR_NORMAL";

        case SENSOR_WARNING:
            return "SENSOR_WARNING";

        case SENSOR_CRITICAL:
            return "SENSOR_CRITICAL";

        case SENSOR_INVALID:
            return "SENSOR_INVALID";

        default:
            return "UNKNOWN";
    }
}
const char *event_type_to_string(ControllerEvent event)
{
    switch(event)
    {
        case EVENT_NONE: 
            return "EVENT_NONE";
        case EVENT_FAULT_DETECTED:
            return "EVENT_FAULT_DETECTED";
        case EVENT_RECOVERY_REQUESTED:
            return "EVENT_RECOVERY_REQUESTED";
        case EVENT_RECOVERY_ACCEPTED:
            return "EVENT_RECOVERY_ACCEPTED";

        case EVENT_RECOVERY_REJECTED:
            return "EVENT_RECOVERY_REJECTED";
        default:
            return "UNKNOWN";
    }
}

void logger_record(LogEntry entry)
{
    FILE *log_file;
    log_file= fopen("controller.log" ,"a");
    if(log_file==NULL)
    {
        printf("Error opening log file\n");
        return;
    }
    fprintf(log_file,"Sensor ID: %d\n",entry.sensor_id);
    fprintf(log_file,"Sensor Status: %s\n",sensor_status_to_string(entry.sensor_status));
    fprintf(log_file,"Event type: %s\n",event_type_to_string(entry.event_type));
    fprintf(log_file, "--------------------\n");

    fclose(log_file);

}