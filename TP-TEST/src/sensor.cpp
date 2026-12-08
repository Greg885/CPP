#include "sensor.h"

Sensor::Sensor()
    : sensorId("unknown"), model("unknown"), location("unknown"),
      installationYear(0), samplingRateHz(0.0), powerDrawMw(0.0), isOutofOrder(false)
{
}

Sensor::Sensor(const std::string& id, const std::string& _model, const std::string& _location,
               int year, double rate, double power, bool outOfOrder)
    : sensorId(id), model(_model), location(_location),
      installationYear(year), samplingRateHz(rate), powerDrawMw(power), isOutofOrder(outOfOrder)
{
}

Sensor::Sensor(const Sensor& other)
    : sensorId(other.sensorId), model(other.model), location(other.location),
      installationYear(other.installationYear), samplingRateHz(other.samplingRateHz),
      powerDrawMw(other.powerDrawMw), isOutofOrder(other.isOutofOrder)
{
}

Sensor::~Sensor()

{
}

std::string Sensor::getSensorId() const { return sensorId; }
std::string Sensor::getModel() const { return model; }
std::string Sensor::getLocation() const { return location; }
int Sensor::getInstallationYear() const { return installationYear; }
double Sensor::getSamplingRateHz() const { return samplingRateHz; }
double Sensor::getPowerDrawMw() const { return powerDrawMw; }
bool Sensor::getIsOutOfOrder() const { return isOutofOrder; }

void Sensor::setSensorId(const std::string& id) { sensorId = id; }
void Sensor::setModel(const std::string& _model) { model = _model; }
void Sensor::setLocation(const std::string& _location) { location = _location; }
void Sensor::setInstallationYear(int year) { installationYear = year; }
void Sensor::setSamplingRateHz(double rate) { samplingRateHz = rate; }
void Sensor::setPowerDrawMw(double power) { powerDrawMw = power; }
void Sensor::setIsOutOfOrder(bool status) { isOutofOrder = status; }

void Sensor::calibrate() const
{
    if (isOutofOrder) {
        std::cout << "Sensor " << sensorId << " is out of order" << std::endl;
    } else {
        std::cout << "Calibrating sensor " << sensorId << " at " << samplingRateHz << " Hz" << std::endl;
    }
}

std::string Sensor::getType() const
{
    return "unknown type";
}

void Sensor::printInfo() const
{
    std::cout << "Sensor of " << getType() << ":" << std::endl;
    std::cout << "Sensor id : " << sensorId << std::endl;
    std::cout << "Model : " << model << std::endl;
    std::cout << "Location : " << location << std::endl;
    std::cout << "Installed in : " << installationYear << std::endl;
    std::cout << "Sampling Rate : " << samplingRateHz << " Hz" << std::endl;
    std::cout << "Power draw : " << powerDrawMw << " mW" << std::endl;

    if (isOutofOrder) {
        std::cout << "This sensor is out of order" << std::endl;
    } else {
        std::cout << "This sensor is working" << std::endl;
    }
}