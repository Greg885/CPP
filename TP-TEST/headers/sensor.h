#ifndef SENSOR_H
#define SENSOR_H
#include <string>
#include <iostream>

class Sensor {

public:
    Sensor();
    Sensor(const std::string& id, const std::string& model, const std::string& location,
           int year, double rate, double power, bool outOfOrder = false);
    Sensor(const Sensor& other);
    virtual ~Sensor();

    std::string getSensorId() const;
    std::string getModel() const;
    std::string getLocation() const;
    int getInstallationYear() const;
    double getSamplingRateHz() const;
    double getPowerDrawMw() const;
    bool getIsOutOfOrder() const;

    void setSensorId(const std::string& id);
    void setModel(const std::string& model);
    void setLocation(const std::string& location);
    void setInstallationYear(int year);
    void setSamplingRateHz(double rate);
    void setPowerDrawMw(double power);
    void setIsOutOfOrder(bool status);

void calibrate() const;
    virtual std::string getType() const;
    virtual void printInfo() const;

    protected:
    std::string sensorId;
    std::string model;
    std::string location;
    int installationYear;
    double samplingRateHz;
    double powerDrawMw;
    bool isOutofOrder;
};

#endif