
#include "sensor_monitor.h"

SensorStatus sensor_check_temperature (float temperature)
{
    if(temperature  < -40.0f || temperature > 125.0f) 
    {
    return SENSOR_INVALID;
    }

    if(temperature  >= 80.0f)
    {
    return SENSOR_CRITICAL;
    }
    else if (temperature >= 60.0f )
    {
    return SENSOR_WARNING;
    }
    else 
    {
    return SENSOR_NORMAL;
    }
}





