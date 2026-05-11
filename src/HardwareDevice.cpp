// Hardware Device implementation
#include "HardwareDevice.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <thread>
#include <chrono>

using namespace std;

HardwareDevice::HardwareDevice(const std::string& deviceId) 
    : rng(std::chrono::steady_clock::now().time_since_epoch().count()),
      bpSystolicDist(90.0, 180.0), bpDiastolicDist(60.0, 120.0),
      oxygenDist(95.0, 100.0), temperatureDist(36.0, 37.5),
      isConnected(false), deviceId(deviceId) {
}

bool HardwareDevice::connect() {
    std::cout << "Connecting to medical device " << deviceId << "..." << std::endl;
    
    // Simulate connection delay
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    
    // Simulate random connection success (90% success rate)
    std::uniform_int_distribution<int> successDist(1, 10);
    int success = successDist(rng);
    
    if (success <= 9) {
        isConnected = true;
        std::cout << "Device connected successfully!" << std::endl;
        return true;
    } else {
        std::cout << "Device connection failed!" << std::endl;
        return false;
    }
}

bool HardwareDevice::disconnect() {
    if (isConnected) {
        std::cout << "Disconnecting from device " << deviceId << "..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        isConnected = false;
        std::cout << "Device disconnected successfully!" << std::endl;
    }
    return false;
}

bool HardwareDevice::isDeviceConnected() const {
    return isConnected;
}

std::string HardwareDevice::getDeviceId() const {
    return deviceId;
}

VitalSigns HardwareDevice::measureVitalSigns() {
    if (!isConnected) {
        std::cout << "Error: Device not connected!" << std::endl;
        return {0.0, 0.0, 0.0, 0.0, time(nullptr)};
    }
    
    std::cout << "Measuring vital signs..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    
    VitalSigns readings;
    readings.bloodPressureSystolic = bpSystolicDist(rng);
    readings.bloodPressureDiastolic = bpDiastolicDist(rng);
    readings.oxygenLevel = oxygenDist(rng);
    readings.temperature = temperatureDist(rng);
    readings.timestamp = time(nullptr);
    
    // Ensure physiological consistency
    if (readings.bloodPressureSystolic < readings.bloodPressureDiastolic) {
        std::swap(readings.bloodPressureSystolic, readings.bloodPressureDiastolic);
    }
    
    if (validateReadings(readings)) {
        std::cout << "✓ Vital signs measured successfully!" << std::endl;
        return readings;
    } else {
        std::cout << "⚠ Abnormal readings detected. Retaking measurements..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        return measureVitalSigns(); // Recursive retry
    }
}

VitalSigns HardwareDevice::simulateAbnormalVitalSigns(const std::string& condition) {
    VitalSigns readings;
    readings.timestamp = time(nullptr);
    
    if (condition == "hypertension" || condition == "high_blood_pressure") {
        readings.bloodPressureSystolic = 160.0 + (rng() % 40);
        readings.bloodPressureDiastolic = 100.0 + (rng() % 20);
        readings.oxygenLevel = 96.0 + (rng() % 4);
        readings.temperature = 36.5 + (rng() % 10) / 10.0;
    } else if (condition == "hypotension" || condition == "low_blood_pressure") {
        readings.bloodPressureSystolic = 80.0 + (rng() % 20);
        readings.bloodPressureDiastolic = 50.0 + (rng() % 20);
        readings.oxygenLevel = 95.0 + (rng() % 5);
        readings.temperature = 36.0 + (rng() % 15) / 10.0;
    } else if (condition == "hypoxia" || condition == "low_oxygen") {
        readings.bloodPressureSystolic = 110.0 + (rng() % 40);
        readings.bloodPressureDiastolic = 70.0 + (rng() % 30);
        readings.oxygenLevel = 85.0 + (rng() % 10);
        readings.temperature = 36.5 + (rng() % 10) / 10.0;
    } else if (condition == "fever" || condition == "high_temperature") {
        readings.bloodPressureSystolic = 120.0 + (rng() % 40);
        readings.bloodPressureDiastolic = 75.0 + (rng() % 35);
        readings.oxygenLevel = 96.0 + (rng() % 4);
        readings.temperature = 38.5 + (rng() % 20) / 10.0;
    } else if (condition == "hypothermia" || condition == "low_temperature") {
        readings.bloodPressureSystolic = 90.0 + (rng() % 30);
        readings.bloodPressureDiastolic = 60.0 + (rng() % 25);
        readings.oxygenLevel = 94.0 + (rng() % 6);
        readings.temperature = 34.5 + (rng() % 15) / 10.0;
    } else if (condition == "critical" || condition == "emergency") {
        // Multiple abnormal values for critical conditions
        readings.bloodPressureSystolic = 60.0 + (rng() % 40);
        readings.bloodPressureDiastolic = 40.0 + (rng() % 30);
        readings.oxygenLevel = 80.0 + (rng() % 15);
        readings.temperature = 35.0 + (rng() % 30) / 10.0;
    } else {
        // Default to normal readings with slight variations
        readings.bloodPressureSystolic = 120.0 + (rng() % 20);
        readings.bloodPressureDiastolic = 80.0 + (rng() % 15);
        readings.oxygenLevel = 97.0 + (rng() % 3);
        readings.temperature = 36.5 + (rng() % 10) / 10.0;
    }
    
    return readings;
}

bool HardwareDevice::calibrateDevice() {
    if (!isConnected) {
        std::cout << "Error: Cannot calibrate. Device not connected!" << std::endl;
        return false;
    }
    
    std::cout << "Calibrating device " << deviceId << "..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    
    // Simulate calibration success (95% success rate)
    std::uniform_int_distribution<int> successDist(1, 20);
    int success = successDist(rng);
    
    if (success <= 19) {
        std::cout << "✓ Device calibrated successfully!" << std::endl;
        return true;
    } else {
        std::cout << "✗ Calibration failed. Please try again." << std::endl;
        return false;
    }
}

bool HardwareDevice::validateReadings(const VitalSigns& readings) {
    // Check for physiologically impossible values
    if (readings.bloodPressureSystolic < 50 || readings.bloodPressureSystolic > 250) {
        return false;
    }
    if (readings.bloodPressureDiastolic < 30 || readings.bloodPressureDiastolic > 150) {
        return false;
    }
    if (readings.oxygenLevel < 70 || readings.oxygenLevel > 100) {
        return false;
    }
    if (readings.temperature < 30.0 || readings.temperature > 42.0) {
        return false;
    }
    
    // Check for reasonable pulse pressure (difference between systolic and diastolic)
    double pulsePressure = readings.bloodPressureSystolic - readings.bloodPressureDiastolic;
    if (pulsePressure < 20 || pulsePressure > 100) {
        return false;
    }
    
    return true;
}

void HardwareDevice::displayDeviceStatus() const {
    std::cout << "\n=== Device Status ===" << std::endl;
    std::cout << "Device ID: " << deviceId << std::endl;
    std::cout << "Status: " << getDeviceStatusString() << std::endl;
    
    if (isConnected) {
        std::cout << "Capabilities: Blood Pressure, Oxygen Saturation, Temperature" << std::endl;
        std::cout << "Calibration: Required periodically" << std::endl;
    }
}

std::string HardwareDevice::getDeviceStatusString() const {
    return isConnected ? "Connected" : "Disconnected";
}
