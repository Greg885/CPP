#include "temperature.h"

TemperatureSensor::TemperatureSensor()
    : Sensor(), measurementRange(0)
{
}

TemperatureSensor::TemperatureSensor(const std::string& id, const std::string& model, const std::string& location,
                                     int year, double rate, double power, int range, bool outOfOrder)
    : Sensor(id, model, location, year, rate, power, outOfOrder), measurementRange(range)
{
}

TemperatureSensor::TemperatureSensor(const TemperatureSensor& other)
    : Sensor(other), measurementRange(other.measurementRange)
{
}

TemperatureSensor::~TemperatureSensor()
{
}

int TemperatureSensor::getMeasurementRange() const
{
    return measurementRange;
}

void TemperatureSensor::setMeasurementRange(int range)
{
    measurementRange = range;
}

std::string TemperatureSensor::getType() const
{
    return "TemperatureSensor";
}

void TemperatureSensor::printInfo() const
{
    Sensor::printInfo();
    std::cout << "Measurement range : " << measurementRange << " degrees" << std::endl;
}