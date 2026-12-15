
#include <stdio.h>
#include "fault_manager.h"
#include "sensor_manager.h"
#include "logger.h"

int main(void)
{
    Sensor sensors[] = {
        {1, 25.0f, SENSOR_INVALID},
        {2, 25.0f, SENSOR_INVALID},
        {3, 25.0f, SENSOR_INVALID},
        {4, 25.0f, SENSOR_INVALID}
    };

    int count = sizeof(sensors) / sizeof(sensors[0]);

    int faulty_sensor_id = -1;
    int recovery_request = 0;

    ControllerState state = CONTROLLER_RUNNING;
    int cycle = 1;

    printf("Industrial controller started\n");
    ControllerState detected_state;
    ControllerEvent event= EVENT_NONE;
    
    
    while (cycle <= 3)
    {
        printf("\n--- Cycle %d ---\n", cycle);
        event = EVENT_NONE;
        // Simulate sensor 3 temperature
        if (cycle == 1)
        {
            sensors[2].value = 90.0f;
        }
        else
        {
            sensors[2].value = 25.0f;
        }

        // Update sensor statuses
        sensor_manager_update(sensors, count);

        // Evaluate faults only when controller is RUNNING
        if (state == CONTROLLER_RUNNING)
        {
            detected_state= fault_management_evaluate(
                sensors,
                count,
                &faulty_sensor_id
            );
    if(detected_state==CONTROLLER_FAULT)
    {
        event= EVENT_FAULT_DETECTED;
        LogEntry log_entry;
for(int i=0;i<count;i++)
{
    if(sensors[i].sensor_id == faulty_sensor_id)
    {
        log_entry.sensor_id = faulty_sensor_id;
        log_entry.sensor_status = sensors[i].status;
        log_entry.event_type = EVENT_FAULT_DETECTED;
        logger_record(log_entry);
        break;
    }
}
    }
    state= controller_state_update(state,event);

            
        }

        // Simulate explicit recovery request in cycle 3
        if (cycle == 3)
        {
            recovery_request = 1;
        }
        else
        {
            recovery_request = 0;
        }
        ControllerState recovery_result;
        
        // Attempt fault recovery
        recovery_result = fault_management_recover(
            sensors,
            count,
            state,
            recovery_request
        );
        if (state == CONTROLLER_FAULT && recovery_request == 1)
{
    LogEntry log_entry;// Create LogEntry
    for(int i=0;i<count;i++)
    {
        if(sensors[i].sensor_id == faulty_sensor_id)
        {
            log_entry.sensor_id=sensors[i].sensor_id;
            log_entry.sensor_status = sensors[i].status;
       
        
        if (recovery_result == CONTROLLER_RUNNING)
        {
            log_entry.event_type = EVENT_RECOVERY_ACCEPTED;
        }
        else
        {
            log_entry.event_type = EVENT_RECOVERY_REJECTED;
        }
        logger_record(log_entry);
        break;// Record faulty sensor ID and current status
    // Decide accepted or rejected event
    // Call logger_record()
    }
}
}
        event=EVENT_NONE;
        if(state==CONTROLLER_FAULT && recovery_request==1 && recovery_result==CONTROLLER_RUNNING)
        {
            event= EVENT_RECOVERY_REQUESTED;
        }
        state = controller_state_update(state, event);

        // Print sensor details
        for (int i = 0; i < count; i++)
        {
            printf("Sensor ID: %d, Temperature: %.2f C | ",
                   sensors[i].sensor_id,
                   sensors[i].value);

            switch (sensors[i].status)
            {
                case SENSOR_NORMAL:
                    printf("NORMAL\n");
                    break;

                case SENSOR_CRITICAL:
                    printf("CRITICAL\n");
                    break;

                case SENSOR_INVALID:
                    printf("INVALID\n");
                    break;

                case SENSOR_WARNING:
                    printf("WARNING\n");
                    break;

                default:
                    printf("UNKNOWN\n");
                    break;
            }
        }

        // Print controller state
        if (state == CONTROLLER_FAULT)
        {
            printf("CONTROLLER FAULT DETECTED\n");
            printf("SAFE SHUTDOWN REQUESTED\n");
            printf("FAULTY SENSOR ID = %d\n", faulty_sensor_id);
        }
        else
        {
            printf("CONTROLLER RUNNING\n");
        }

        cycle++;
    }

    return 0;
}