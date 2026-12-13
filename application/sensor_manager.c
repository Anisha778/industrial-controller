#include "sensor_manager.h"


#include<stdio.h>

void sensor_manager_update(Sensor sensors[], int count)
{

    for(int i=0;i<count;i++)
    {
      sensors[i].status= sensor_check_temperature(sensors[i].value);
      
    }



}