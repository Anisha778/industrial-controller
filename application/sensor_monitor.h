#ifndef SENSOR_MONITOR_H
#define SENSOR_MONITOR_H


typedef enum{
    SENSOR_NORMAL,
    SENSOR_WARNING,
    SENSOR_CRITICAL,
    SENSOR_INVALID
}SensorStatus;

SensorStatus sensor_check_temperature (float temperature);

#endif
