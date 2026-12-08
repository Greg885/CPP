#ifndef WEATHERSTATION_H
#define WEATHERSTATION_H

#include <string>
#include <vector>
#include <iostream>
#include "sensor.h"

class WeatherStation {
public:
    WeatherStation(const std::string& name = "Unknown Station");
    ~WeatherStation();

    std::string getName() const;
    void setName(const std::string& name);

    void listSensors() const;
    bool addSensor(Sensor* sensor);
    Sensor* searchSensorById(const std::string& id) const;
    bool removeSensorById(const std::string& id);
    double averagePowerDrawByType(const std::string& type) const;

private:
    std::string name;
    static int MAX_SENSORS;
    std::vector<Sensor*> sensors;
};

#endif