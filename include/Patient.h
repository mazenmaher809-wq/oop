#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <vector>
#include <ctime>

using namespace std;

enum class TriageLevel {
    IMMEDIATE = 1,    // Red - Life threatening
    URGENT = 2,       // Orange - Potentially life threatening
    DELAYED = 3,      // Yellow - Serious but not immediately life threatening
    MINIMAL = 4       // Green - Minor injuries/illnesses
};

struct VitalSigns {
    double bloodPressureSystolic;
    double bloodPressureDiastolic;
    double oxygenLevel;
    double temperature;
    time_t timestamp;
};

struct Symptom {
    std::string description;
    int severity;  // 1-10 scale
    time_t onsetTime;
};

class Patient {
private:
    int patientId;
    std::string name;
    int age;
    std::string gender;
    std::vector<Symptom> symptoms;
    VitalSigns vitalSigns;
    TriageLevel triageLevel;
    std::string aiDiagnosis;
    time_t arrivalTime;
    int priorityScore;

public:
    Patient(int id, const std::string& name, int age, const std::string& gender);
    
    // Getters
    int getPatientId() const;
    std::string getName() const;
    int getAge() const;
    std::string getGender() const;
    const std::vector<Symptom>& getSymptoms() const;
    VitalSigns getVitalSigns() const;
    TriageLevel getTriageLevel() const;
    std::string getAIDiagnosis() const;
    time_t getArrivalTime() const;
    int getPriorityScore() const;
    
    // Setters
    void setName(const std::string& name);
    void setAge(int age);
    void setGender(const std::string& gender);
    void addSymptom(const std::string& description, int severity);
    void setVitalSigns(const VitalSigns& vitals);
    void setTriageLevel(TriageLevel level);
    void setAIDiagnosis(const std::string& diagnosis);
    void calculatePriorityScore();
    
    // Utility methods
    std::string getTriageLevelString() const;
    void displayPatientInfo() const;
    std::string serializeForDatabase() const;
    void deserializeFromDatabase(const std::string& data);
};

#endif // PATIENT_H
