#ifndef EMERGENCYSORTER_H
#define EMERGENCYSORTER_H

#include "Patient.h"
#include "DatabaseManager.h"
#include "AISymptomAnalyzer.h"
#include <vector>
#include <queue>

using namespace std;

struct SortingCriteria {
    bool usePriorityScore;
    bool useTriageLevel;
    bool useArrivalTime;
    bool useAge;
    bool useVitalSigns;
    
    SortingCriteria() : usePriorityScore(true), useTriageLevel(true), 
                       useArrivalTime(false), useAge(true), useVitalSigns(true) {}
};

class EmergencySorter {
private:
    DatabaseManager* databaseManager;
    AISymptomAnalyzer* aiAnalyzer;
    SortingCriteria criteria;
    
    // Sorting algorithms
    std::vector<Patient> sortByPriorityScore(const std::vector<Patient>& patients);
    std::vector<Patient> sortByTriageLevel(const std::vector<Patient>& patients);
    std::vector<Patient> sortByArrivalTime(const std::vector<Patient>& patients);
    std::vector<Patient> sortByAge(const std::vector<Patient>& patients);
    std::vector<Patient> sortByVitalSigns(const std::vector<Patient>& patients);
    
    // Advanced sorting with multiple criteria
    std::vector<Patient> multiCriteriaSort(const std::vector<Patient>& patients);
    double calculateCompositeScore(const Patient& patient);
    
    // Triage algorithms
    TriageLevel determineTriageLevel(const Patient& patient);
    void updatePatientPriorities();
    
public:
    EmergencySorter(DatabaseManager* dbManager, AISymptomAnalyzer* analyzer);
    
    // Main sorting functions
    std::vector<Patient> sortPatients();
    std::vector<Patient> sortPatientsByCriteria(const SortingCriteria& customCriteria);
    
    // Queue management
    Patient getNextPatient();
    std::vector<Patient> getTopPriorityPatients(int count);
    std::vector<Patient> getPatientsByTriage(TriageLevel level);
    
    // Triage operations
    void triageNewPatient(Patient& patient);
    void retriageAllPatients();
    void updatePatientTriage(int patientId);
    
    // Priority calculations
    void recalculateAllPriorities();
    int calculateEmergencyScore(const Patient& patient);
    
    // Display functions
    void displaySortedQueue();
    void displayTriageBreakdown();
    void displayWaitingTimes();
    
    // Statistics and analysis
    double getAverageWaitTime();
    int getEstimatedWaitTime(int patientId);
    std::vector<Patient> getOverduePatients();
    
    // Configuration
    void setSortingCriteria(const SortingCriteria& newCriteria);
    SortingCriteria getSortingCriteria() const;
    
    // Emergency operations
    void handleCodeBlue();  // For critical patients
    void handleMassCasualty(int patientCount);
    void optimizeForCurrentLoad();
};

#endif // EMERGENCYSORTER_H
