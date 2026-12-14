#include "fault_manager.h"



ControllerState fault_management_recover(
    Sensor sensors[],
    int count,
    ControllerState current_state,
    int recovery_request //1-recovery requested, 0-not requested
)

{
    if(current_state!= CONTROLLER_FAULT)
    {
        return current_state;
    }
    if (recovery_request == 0)
{
    return current_state;
}
for(int i=0;i<count;i++)
{
    if((sensors[i].status== SENSOR_CRITICAL)||(sensors[i].status==SENSOR_INVALID))
    {
        return CONTROLLER_FAULT;

    }
    
}
return CONTROLLER_RUNNING;
}
    
   ControllerState fault_management_evaluate(
    Sensor sensors[],
    int count,
    int *faulty_sensor_id
    )  
    
{
    *faulty_sensor_id = -1;
for(int i=0;i<count;i++)
{
    if((sensors[i].status== SENSOR_CRITICAL)|| (sensors[i].status==SENSOR_INVALID))
    {
       * faulty_sensor_id= sensors[i].sensor_id;
        return CONTROLLER_FAULT;
      

    }
    
}
return CONTROLLER_RUNNING;
}
