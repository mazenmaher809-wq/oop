#ifndef HARDWAREDEVICE_H
#define HARDWAREDEVICE_H

#include "Patient.h"
#include <random>
#include <chrono>

using namespace std;

class HardwareDevice {
private:
    std::mt19937 rng;
    std::uniform_real_distribution<double> bpSystolicDist;
    std::uniform_real_distribution<double> bpDiastolicDist;
    std::uniform_real_distribution<double> oxygenDist;
    std::uniform_real_distribution<double> temperatureDist;
    bool isConnected;
    std::string deviceId;
    
public:
    HardwareDevice(const std::string& deviceId = "MED-DEVICE-001");
    
    // Device management
    bool connect();
    bool disconnect();
    bool isDeviceConnected() const;
    std::string getDeviceId() const;
    
    // Vital signs measurement
    VitalSigns measureVitalSigns();
    VitalSigns simulateAbnormalVitalSigns(const std::string& condition);
    
    // Calibration and validation
    bool calibrateDevice();
    bool validateReadings(const VitalSigns& readings);
    
    // Device status
    void displayDeviceStatus() const;
    std::string getDeviceStatusString() const;
};

#endif // HARDWAREDEVICE_H
