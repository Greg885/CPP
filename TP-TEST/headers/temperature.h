#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include "sensor.h"

class TemperatureSensor : public Sensor {
public:
    TemperatureSensor();
    TemperatureSensor(const std::string& id, const std::string& model, const std::string& location,
                      int year, double rate, double power, int range, bool outOfOrder = false);
    TemperatureSensor(const TemperatureSensor& other);
    virtual ~TemperatureSensor();

    int getMeasurementRange() const;
    void setMeasurementRange(int range);

    virtual std::string getType() const override;
    virtual void printInfo() const override;

private:
    int measurementRange;
};

#endif