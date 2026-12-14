#include "fault_manager.h"


//fault_recovery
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
//fault evaluation 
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
//FSM for getting next state of controller
ControllerState controller_state_update(ControllerState current_state, ControllerEvent event)
{
    switch(current_state)
    {
    case CONTROLLER_RUNNING: switch(event)
         {
           case EVENT_NONE: 
                return CONTROLLER_RUNNING;
            
           case EVENT_FAULT_DETECTED: 
                return CONTROLLER_FAULT;
                
           case EVENT_RECOVERY_REQUESTED: 
                return CONTROLLER_RUNNING;
                
            default:
                 return CONTROLLER_FAULT;
                
         } 
         
    
    case CONTROLLER_FAULT: switch (event)
    {
    case EVENT_NONE:
        return CONTROLLER_FAULT;
        
    case EVENT_FAULT_DETECTED:
        return CONTROLLER_FAULT;
        
    case EVENT_RECOVERY_REQUESTED:
        return CONTROLLER_RUNNING;
        
    default:
        return CONTROLLER_FAULT;
        
    }
    
    default: 
    return CONTROLLER_FAULT;
    
}
}
