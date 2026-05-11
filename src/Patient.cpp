#include "Patient.h"

// Patient class implementation
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

Patient::Patient(int id, const string& name, int age, const string& gender)
    : patientId(id), name(name), age(age), gender(gender), triageLevel(TriageLevel::MINIMAL),
      arrivalTime(time(nullptr)), priorityScore(0) {
    
    vitalSigns = {0.0, 0.0, 0.0, 0.0, time(nullptr)};
}

int Patient::getPatientId() const {
    return patientId;
}

string Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

string Patient::getGender() const {
    return gender;
}

const vector<Symptom>& Patient::getSymptoms() const {
    return symptoms;
}

VitalSigns Patient::getVitalSigns() const {
    return vitalSigns;
}

TriageLevel Patient::getTriageLevel() const {
    return triageLevel;
}

string Patient::getAIDiagnosis() const {
    return aiDiagnosis;
}

time_t Patient::getArrivalTime() const {
    return arrivalTime;
}

int Patient::getPriorityScore() const {
    return priorityScore;
}

void Patient::addSymptom(const string& description, int severity) {
    symptoms.push_back({description, severity, time(nullptr)});
}

void Patient::setName(const string& newName) {
    name = newName;
}

void Patient::setAge(int newAge) {
    age = newAge;
}

void Patient::setGender(const string& newGender) {
    gender = newGender;
}

void Patient::setVitalSigns(const VitalSigns& vitals) {
    vitalSigns = vitals;
}

void Patient::setTriageLevel(TriageLevel level) {
    triageLevel = level;
}

void Patient::setAIDiagnosis(const string& diagnosis) {
    aiDiagnosis = diagnosis;
}

void Patient::calculatePriorityScore() {
    priorityScore = 0;
    
    // Age factor (elderly and infants get higher priority)
    if (age < 5 || age > 65) {
        priorityScore += 10;
    } else if (age < 12 || age > 50) {
        priorityScore += 5;
    }
    
    // Vital signs factor
    if (vitalSigns.bloodPressureSystolic > 180 || vitalSigns.bloodPressureSystolic < 90) {
        priorityScore += 15;
    }
    if (vitalSigns.oxygenLevel < 90) {
        priorityScore += 20;
    } else if (vitalSigns.oxygenLevel < 95) {
        priorityScore += 10;
    }
    if (vitalSigns.temperature > 39.0 || vitalSigns.temperature < 35.0) {
        priorityScore += 15;
    } else if (vitalSigns.temperature > 38.0 || vitalSigns.temperature < 36.0) {
        priorityScore += 5;
    }
    
    // Symptoms factor
    for (const auto& symptom : symptoms) {
        priorityScore += symptom.severity;
    }
    
    // AI diagnosis factor
    if (!aiDiagnosis.empty()) {
        if (aiDiagnosis.find("critical") != string::npos || 
            aiDiagnosis.find("emergency") != string::npos) {
            priorityScore += 25;
        } else if (aiDiagnosis.find("urgent") != string::npos) {
            priorityScore += 15;
        }
    }
    
    // Adjust based on triage level
    switch (triageLevel) {
        case TriageLevel::IMMEDIATE:
            priorityScore += 50;
            break;
        case TriageLevel::URGENT:
            priorityScore += 30;
            break;
        case TriageLevel::DELAYED:
            priorityScore += 15;
            break;
        case TriageLevel::MINIMAL:
            priorityScore += 5;
            break;
    }
}

string Patient::getTriageLevelString() const {
    switch (triageLevel) {
        case TriageLevel::IMMEDIATE: return "IMMEDIATE (Red)";
        case TriageLevel::URGENT: return "URGENT (Orange)";
        case TriageLevel::DELAYED: return "DELAYED (Yellow)";
        case TriageLevel::MINIMAL: return "MINIMAL (Green)";
        default: return "UNKNOWN";
    }
}

void Patient::displayPatientInfo() const {
    cout << "\n=== Patient Information ===" << endl;
    cout << "ID: " << patientId << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Gender: " << gender << endl;
    cout << "Triage Level: " << getTriageLevelString() << endl;
    cout << "Priority Score: " << priorityScore << endl;
    
    cout << "\nVital Signs:" << endl;
    cout << "Blood Pressure: " << vitalSigns.bloodPressureSystolic << "/" 
              << vitalSigns.bloodPressureDiastolic << " mmHg" << endl;
    cout << "Oxygen Level: " << vitalSigns.oxygenLevel << "%" << endl;
    cout << "Temperature: " << fixed << setprecision(1) 
              << vitalSigns.temperature << "°C" << endl;
    
    if (!symptoms.empty()) {
        cout << "\nSymptoms:" << endl;
        for (const auto& symptom : symptoms) {
            cout << "- " << symptom.description << " (Severity: " << symptom.severity << "/10)" << endl;
        }
    }
    
    if (!aiDiagnosis.empty()) {
        cout << "\nAI Diagnosis: " << aiDiagnosis << endl;
    }
    
    char timeStr[26];
    ctime_s(timeStr, sizeof(timeStr), &arrivalTime);
    cout << "Arrival Time: " << timeStr;
}

string Patient::serializeForDatabase() const {
    stringstream ss;
    ss << patientId << "|" << name << "|" << age << "|" << gender << "|"
       << static_cast<int>(triageLevel) << "|" << priorityScore << "|"
       << vitalSigns.bloodPressureSystolic << "|" << vitalSigns.bloodPressureDiastolic << "|"
       << vitalSigns.oxygenLevel << "|" << vitalSigns.temperature << "|"
       << aiDiagnosis << "|" << arrivalTime << "|";
    
    // Serialize symptoms
    for (size_t i = 0; i < symptoms.size(); ++i) {
        if (i > 0) ss << ";";
        ss << symptoms[i].description << "," << symptoms[i].severity << "," << symptoms[i].onsetTime;
    }
    
    return ss.str();
}

void Patient::deserializeFromDatabase(const string& data) {
    stringstream ss(data);
    string segment;
    vector<string> segments;
    
    while (getline(ss, segment, '|')) {
        segments.push_back(segment);
    }
    
    if (segments.size() >= 12) {
        patientId = stoi(segments[0]);
        name = segments[1];
        age = stoi(segments[2]);
        gender = segments[3];
        triageLevel = static_cast<TriageLevel>(stoi(segments[4]));
        priorityScore = stoi(segments[5]);
        vitalSigns.bloodPressureSystolic = stod(segments[6]);
        vitalSigns.bloodPressureDiastolic = stod(segments[7]);
        vitalSigns.oxygenLevel = stod(segments[8]);
        vitalSigns.temperature = stod(segments[9]);
        aiDiagnosis = segments[10];
        arrivalTime = stoll(segments[11]);
        
        // Deserialize symptoms if present
        if (segments.size() > 12 && !segments[12].empty()) {
            stringstream symptomStream(segments[12]);
            string symptomData;
            symptoms.clear();
            
            while (getline(symptomStream, symptomData, ';')) {
                stringstream symptomParts(symptomData);
                string part;
                vector<string> parts;
                
                while (getline(symptomParts, part, ',')) {
                    parts.push_back(part);
                }
                
                if (parts.size() >= 3) {
                    symptoms.push_back({parts[0], stoi(parts[1]), stoll(parts[2])});
                }
            }
        }
    }
}
