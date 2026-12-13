#include "fault_manager.h"

ControllerState fault_management_evaluate(Sensor sensors[],int count,int *faulty_sensor_id)
{
     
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