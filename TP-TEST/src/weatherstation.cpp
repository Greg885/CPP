#include "weatherstation.h"

int WeatherStation::MAX_SENSORS = 10;

WeatherStation::WeatherStation(const std::string& _name)
    : name(_name)
{
}

WeatherStation::~WeatherStation()
{
    for (unsigned int i = 0; i < sensors.size(); i++) {
        delete sensors[i];
    }
}

std::string WeatherStation::getName() const
{
    return name;
}

void WeatherStation::setName(const std::string& _name)
{
    name = _name;
}

void WeatherStation::listSensors() const
{
    std::cout << "Station : " << name << std::endl;
    for (unsigned int i = 0; i < sensors.size(); i++) {
        sensors[i]->printInfo();
        std::cout << std::endl;
    }
}

bool WeatherStation::addSensor(Sensor* sensor)
{
    if (sensor == nullptr || (int)sensors.size() >= MAX_SENSORS) {
        return false;
    }

    for (unsigned int i = 0; i < sensors.size(); i++) {
        if (sensors[i]->getSensorId() == sensor->getSensorId()) {
            return false;
        }
    }

    unsigned int pos = 0;
    while (pos < sensors.size() && sensors[pos]->getSensorId() < sensor->getSensorId()) {
        pos++;
    }

    sensors.insert(sensors.begin() + pos, sensor);
    return true;
}

bool WeatherStation::removeSensorById(const std::string& id)
{
    for (unsigned int i = 0; i < sensors.size(); i++) {
        if (sensors[i]->getSensorId() == id) {
            delete sensors[i];
            sensors.erase(sensors.begin() + i);
            return true;
        }
    }
    return false;
}