#include <iostream>
#include "sensor.h"
#include "temperature.h"
#include "weatherstation.h"

int main()
{
    WeatherStation station("Station de Greg");

    Sensor* s1 = new TemperatureSensor("snr-0030", "DHT22", "Toit - Nord", 2024, 2.0, 10.0, 120, false);
    Sensor* s2 = new TemperatureSensor("snr-0010", "DS18B20", "Jardin", 2023, 1.0, 20.0, 150, false);
    Sensor* s3 = new Sensor("snr-0020", "Generic-X", "Abri", 2025, 0.5, 15.0, true);
    Sensor* s4 = new TemperatureSensor("snr-0010", "Doublon", "Toit - Sud", 2025, 1.0, 5.0, 100, false);

    station.addSensor(s1);
    station.addSensor(s2);
    station.addSensor(s3);

    if (!station.addSensor(s4)) {
        delete s4;
    }

    station.listSensors();

    s3->calibrate();
    s1->calibrate();

    std::cout << std::endl;
    if (station.removeSensorById("snr-0020")) {
        std::cout << "Sensor snr-0020 removed." << std::endl;
    }

    std::cout << std::endl;
    station.listSensors();

    return 0;
}