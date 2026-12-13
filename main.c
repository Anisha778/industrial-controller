#include <stdio.h>
#include "sensor_manager.h"

int main(void)
{
    Sensor sensors[]={
        {1, -40.0f, SENSOR_INVALID},
    {2, 60.0f, SENSOR_INVALID},
    {3, 80.0f, SENSOR_INVALID},
    {4, 125.0f, SENSOR_INVALID}
    };

    /*float test_temperatures[]=
    {   -50.0f,
         25.0f,
         65.0f,
         90.0f,
        130.0f
    };*/
    int count= sizeof(sensors)/sizeof(sensors[0]);
    printf("Industrial controller started\n");
    sensor_manager_update(sensors,count);
    for(int i=0;i<count;i++)
    {

    //SensorStatus status= sensor_check_temperature(test_temperatures[i]);
    
    printf("Sensor ID: %d, Temperature: %.2f C | ",
       sensors[i].sensor_id,
       sensors[i].value);
    //printf("test_temperature = %.2f\n",test_temperatures[i]);
    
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
        break;
    }
}

    return 0;
}