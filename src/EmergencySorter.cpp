// EmergencySorter implementation
#include "EmergencySorter.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <ctime>

using namespace std;

EmergencySorter::EmergencySorter(DatabaseManager* dbManager, AISymptomAnalyzer* analyzer) 
    : databaseManager(dbManager), aiAnalyzer(analyzer) {
}

std::vector<Patient> EmergencySorter::sortByPriorityScore(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [](const Patient& a, const Patient& b) {
                  return a.getPriorityScore() > b.getPriorityScore();
              });
    return sorted;
}

std::vector<Patient> EmergencySorter::sortByTriageLevel(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [](const Patient& a, const Patient& b) {
                  return static_cast<int>(a.getTriageLevel()) < static_cast<int>(b.getTriageLevel());
              });
    return sorted;
}

std::vector<Patient> EmergencySorter::sortByArrivalTime(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [](const Patient& a, const Patient& b) {
                  return a.getArrivalTime() < b.getArrivalTime();
              });
    return sorted;
}

std::vector<Patient> EmergencySorter::sortByAge(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [](const Patient& a, const Patient& b) {
                  // Prioritize elderly and infants
                  int ageScoreA = (a.getAge() < 5 || a.getAge() > 65) ? 100 : 
                                 (a.getAge() < 12 || a.getAge() > 50) ? 50 : 0;
                  int ageScoreB = (b.getAge() < 5 || b.getAge() > 65) ? 100 : 
                                 (b.getAge() < 12 || b.getAge() > 50) ? 50 : 0;
                  return ageScoreA > ageScoreB;
              });
    return sorted;
}

std::vector<Patient> EmergencySorter::sortByVitalSigns(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [](const Patient& a, const Patient& b) {
                  VitalSigns vitalsA = a.getVitalSigns();
                  VitalSigns vitalsB = b.getVitalSigns();
                  
                  // Calculate vital signs risk score
                  int riskA = 0, riskB = 0;
                  
                  // Blood pressure risk
                  if (vitalsA.bloodPressureSystolic > 180 || vitalsA.bloodPressureSystolic < 90) riskA += 20;
                  if (vitalsB.bloodPressureSystolic > 180 || vitalsB.bloodPressureSystolic < 90) riskB += 20;
                  
                  // Oxygen level risk
                  if (vitalsA.oxygenLevel < 90) riskA += 30;
                  else if (vitalsA.oxygenLevel < 95) riskA += 15;
                  if (vitalsB.oxygenLevel < 90) riskB += 30;
                  else if (vitalsB.oxygenLevel < 95) riskB += 15;
                  
                  // Temperature risk
                  if (vitalsA.temperature > 39.0 || vitalsA.temperature < 35.0) riskA += 20;
                  if (vitalsB.temperature > 39.0 || vitalsB.temperature < 35.0) riskB += 20;
                  
                  return riskA > riskB;
              });
    return sorted;
}

double EmergencySorter::calculateCompositeScore(const Patient& patient) {
    double score = 0.0;
    
    if (criteria.usePriorityScore) {
        score += patient.getPriorityScore() * 0.4;
    }
    
    if (criteria.useTriageLevel) {
        int triageScore = 0;
        switch (patient.getTriageLevel()) {
            case TriageLevel::IMMEDIATE: triageScore = 100; break;
            case TriageLevel::URGENT: triageScore = 75; break;
            case TriageLevel::DELAYED: triageScore = 50; break;
            case TriageLevel::MINIMAL: triageScore = 25; break;
        }
        score += triageScore * 0.3;
    }
    
    if (criteria.useAge) {
        int age = patient.getAge();
        if (age < 5 || age > 65) {
            score += 20;
        } else if (age < 12 || age > 50) {
            score += 10;
        }
    }
    
    if (criteria.useVitalSigns) {
        VitalSigns vitals = patient.getVitalSigns();
        double vitalScore = 0;
        
        if (vitals.bloodPressureSystolic > 180 || vitals.bloodPressureSystolic < 90) vitalScore += 15;
        if (vitals.oxygenLevel < 90) vitalScore += 25;
        if (vitals.temperature > 39.0 || vitals.temperature < 35.0) vitalScore += 15;
        
        score += vitalScore;
    }
    
    if (criteria.useArrivalTime) {
        time_t now = time(nullptr);
        double waitHours = difftime(now, patient.getArrivalTime()) / 3600.0;
        score += waitHours * 2; // Add points for longer waiting times
    }
    
    return score;
}

std::vector<Patient> EmergencySorter::multiCriteriaSort(const std::vector<Patient>& patients) {
    std::vector<Patient> sorted = patients;
    std::sort(sorted.begin(), sorted.end(),
              [this](const Patient& a, const Patient& b) {
                  return calculateCompositeScore(a) > calculateCompositeScore(b);
              });
    return sorted;
}

std::vector<Patient> EmergencySorter::sortPatients() {
    std::vector<Patient> patients = databaseManager->loadAllPatients();
    
    // Update priorities before sorting
    updatePatientPriorities();
    
    if (criteria.usePriorityScore && criteria.useTriageLevel && 
        criteria.useAge && criteria.useVitalSigns) {
        return multiCriteriaSort(patients);
    } else if (criteria.usePriorityScore) {
        return sortByPriorityScore(patients);
    } else if (criteria.useTriageLevel) {
        return sortByTriageLevel(patients);
    } else if (criteria.useArrivalTime) {
        return sortByArrivalTime(patients);
    } else if (criteria.useAge) {
        return sortByAge(patients);
    } else if (criteria.useVitalSigns) {
        return sortByVitalSigns(patients);
    }
    
    // Default to priority score sorting
    return sortByPriorityScore(patients);
}

std::vector<Patient> EmergencySorter::sortPatientsByCriteria(const SortingCriteria& customCriteria) {
    criteria = customCriteria;
    return sortPatients();
}

Patient EmergencySorter::getNextPatient() {
    std::vector<Patient> sortedPatients = sortPatients();
    
    if (!sortedPatients.empty()) {
        return sortedPatients[0];
    }
    
    return Patient(-1, "", 0, ""); // Return invalid patient if no patients
}

std::vector<Patient> EmergencySorter::getTopPriorityPatients(int count) {
    std::vector<Patient> sortedPatients = sortPatients();
    std::vector<Patient> topPatients;
    
    int actualCount = std::min(count, static_cast<int>(sortedPatients.size()));
    for (int i = 0; i < actualCount; ++i) {
        topPatients.push_back(sortedPatients[i]);
    }
    
    return topPatients;
}

std::vector<Patient> EmergencySorter::getPatientsByTriage(TriageLevel level) {
    return databaseManager->getPatientsByTriageLevel(level);
}

TriageLevel EmergencySorter::determineTriageLevel(const Patient& patient) {
    int priorityScore = patient.getPriorityScore();
    VitalSigns vitals = patient.getVitalSigns();
    
    // Critical indicators
    if (vitals.bloodPressureSystolic < 80 || vitals.oxygenLevel < 85 || 
        vitals.temperature > 40.0 || vitals.temperature < 34.0) {
        return TriageLevel::IMMEDIATE;
    }
    
    // Urgent indicators
    if (vitals.bloodPressureSystolic < 100 || vitals.oxygenLevel < 92 || 
        vitals.temperature > 39.0 || vitals.temperature < 35.5 || 
        priorityScore > 80) {
        return TriageLevel::URGENT;
    }
    
    // Delayed indicators
    if (priorityScore > 40 || vitals.bloodPressureSystolic > 160 || 
        vitals.temperature > 38.0 || vitals.temperature < 36.0) {
        return TriageLevel::DELAYED;
    }
    
    // Default to minimal
    return TriageLevel::MINIMAL;
}

void EmergencySorter::triageNewPatient(Patient& patient) {
    // Calculate priority score
    patient.calculatePriorityScore();
    
    // Determine triage level
    TriageLevel triageLevel = determineTriageLevel(patient);
    patient.setTriageLevel(triageLevel);
    
    // Get AI diagnosis if symptoms are present
    if (!patient.getSymptoms().empty()) {
        DiagnosticResult result = aiAnalyzer->analyzePatient(patient);
        patient.setAIDiagnosis(result.primaryCondition);
        
        // Adjust triage level based on AI diagnosis
        if (result.urgencyLevel == "critical") {
            patient.setTriageLevel(TriageLevel::IMMEDIATE);
        } else if (result.urgencyLevel == "urgent") {
            patient.setTriageLevel(TriageLevel::URGENT);
        }
        
        // Recalculate priority with new triage level
        patient.calculatePriorityScore();
    }
    
    // Save the updated patient
    databaseManager->updatePatient(patient);
}

void EmergencySorter::retriageAllPatients() {
    std::vector<Patient> patients = databaseManager->loadAllPatients();
    
    std::cout << "Retriaging all patients..." << std::endl;
    
    for (auto& patient : patients) {
        triageNewPatient(patient);
    }
    
    std::cout << "Retriage completed for " << patients.size() << " patients." << std::endl;
}

void EmergencySorter::updatePatientTriage(int patientId) {
    Patient patient = databaseManager->loadPatient(patientId);
    
    if (patient.getPatientId() != -1) {
        triageNewPatient(patient);
        std::cout << "Patient " << patientId << " triage updated successfully." << std::endl;
    } else {
        std::cout << "Patient " << patientId << " not found." << std::endl;
    }
}

void EmergencySorter::recalculateAllPriorities() {
    std::vector<Patient> patients = databaseManager->loadAllPatients();
    
    for (auto& patient : patients) {
        patient.calculatePriorityScore();
        databaseManager->updatePatient(patient);
    }
    
    std::cout << "Priority scores recalculated for " << patients.size() << " patients." << std::endl;
}

int EmergencySorter::calculateEmergencyScore(const Patient& patient) {
    int score = 0;
    
    // Base score from priority
    score += patient.getPriorityScore();
    
    // Additional scoring based on vital signs
    VitalSigns vitals = patient.getVitalSigns();
    
    if (vitals.bloodPressureSystolic < 80) score += 50;
    else if (vitals.bloodPressureSystolic < 100) score += 25;
    else if (vitals.bloodPressureSystolic > 180) score += 30;
    
    if (vitals.oxygenLevel < 85) score += 60;
    else if (vitals.oxygenLevel < 92) score += 30;
    else if (vitals.oxygenLevel < 95) score += 15;
    
    if (vitals.temperature > 40.0) score += 40;
    else if (vitals.temperature > 39.0) score += 20;
    else if (vitals.temperature < 35.0) score += 35;
    else if (vitals.temperature < 36.0) score += 10;
    
    // Age factor
    int age = patient.getAge();
    if (age < 5 || age > 65) score += 20;
    else if (age < 12 || age > 50) score += 10;
    
    return score;
}

void EmergencySorter::displaySortedQueue() {
    std::vector<Patient> sortedPatients = sortPatients();
    
    if (sortedPatients.empty()) {
        std::cout << "No patients in the queue." << std::endl;
        return;
    }
    
    std::cout << "\n=== Emergency Department Queue ===" << std::endl;
    std::cout << std::left << std::setw(6) << "Pos" 
              << std::setw(8) << "ID" 
              << std::setw(20) << "Name"
              << std::setw(8) << "Age"
              << std::setw(12) << "Triage"
              << std::setw(10) << "Priority"
              << std::setw(10) << "Emergency"
              << std::setw(15) << "Wait Time" << std::endl;
    std::cout << std::string(90, '-') << std::endl;
    
    time_t now = time(nullptr);
    
    for (size_t i = 0; i < sortedPatients.size(); ++i) {
        const auto& patient = sortedPatients[i];
        double waitMinutes = difftime(now, patient.getArrivalTime()) / 60.0;
        
        std::cout << std::left << std::setw(6) << (i + 1)
                  << std::setw(8) << patient.getPatientId()
                  << std::setw(20) << patient.getName()
                  << std::setw(8) << patient.getAge()
                  << std::setw(12) << patient.getTriageLevelString().substr(0, 11)
                  << std::setw(10) << patient.getPriorityScore()
                  << std::setw(10) << calculateEmergencyScore(patient)
                  << std::setw(14) << std::fixed << std::setprecision(0) << waitMinutes << " min" << std::endl;
    }
}

void EmergencySorter::displayTriageBreakdown() {
    DatabaseStats stats = databaseManager->getStatistics();
    
    std::cout << "\n=== Triage Level Breakdown ===" << std::endl;
    std::cout << "Critical (Red):    " << stats.criticalPatients << " patients" << std::endl;
    std::cout << "Urgent (Orange):   " << stats.urgentPatients << " patients" << std::endl;
    std::cout << "Delayed (Yellow):  " << stats.delayedPatients << " patients" << std::endl;
    std::cout << "Minimal (Green):   " << stats.minimalPatients << " patients" << std::endl;
    std::cout << "Total:             " << stats.totalPatients << " patients" << std::endl;
    
    // Display percentages
    if (stats.totalPatients > 0) {
        std::cout << "\nPercentage Distribution:" << std::endl;
        std::cout << "Critical: " << std::fixed << std::setprecision(1) 
                  << (stats.criticalPatients * 100.0 / stats.totalPatients) << "%" << std::endl;
        std::cout << "Urgent: " << std::fixed << std::setprecision(1) 
                  << (stats.urgentPatients * 100.0 / stats.totalPatients) << "%" << std::endl;
        std::cout << "Delayed: " << std::fixed << std::setprecision(1) 
                  << (stats.delayedPatients * 100.0 / stats.totalPatients) << "%" << std::endl;
        std::cout << "Minimal: " << std::fixed << std::setprecision(1) 
                  << (stats.minimalPatients * 100.0 / stats.totalPatients) << "%" << std::endl;
    }
}

void EmergencySorter::displayWaitingTimes() {
    std::vector<Patient> patients = databaseManager->loadAllPatients();
    time_t now = time(nullptr);
    
    if (patients.empty()) {
        std::cout << "No patients currently waiting." << std::endl;
        return;
    }
    
    std::cout << "\n=== Patient Waiting Times ===" << std::endl;
    std::cout << std::left << std::setw(8) << "ID" 
              << std::setw(20) << "Name"
              << std::setw(12) << "Triage"
              << std::setw(15) << "Wait Time"
              << std::setw(15) << "Est. Remaining" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    // Sort by arrival time to show who's been waiting longest
    std::vector<Patient> sortedByArrival = sortByArrivalTime(patients);
    
    for (const auto& patient : sortedByArrival) {
        double waitMinutes = difftime(now, patient.getArrivalTime()) / 60.0;
        int estimatedRemaining = getEstimatedWaitTime(patient.getPatientId());
        
        std::cout << std::left << std::setw(8) << patient.getPatientId()
                  << std::setw(20) << patient.getName()
                  << std::setw(12) << patient.getTriageLevelString().substr(0, 11)
                  << std::setw(14) << std::fixed << std::setprecision(0) << waitMinutes << " min"
                  << std::setw(14) << estimatedRemaining << " min" << std::endl;
    }
}

double EmergencySorter::getAverageWaitTime() {
    DatabaseStats stats = databaseManager->getStatistics();
    return static_cast<double>(stats.averageWaitTime);
}

int EmergencySorter::getEstimatedWaitTime(int patientId) {
    Patient targetPatient = databaseManager->loadPatient(patientId);
    if (targetPatient.getPatientId() == -1) {
        return -1;
    }
    
    std::vector<Patient> sortedPatients = sortPatients();
    
    // Find the position of the target patient
    int position = -1;
    for (size_t i = 0; i < sortedPatients.size(); ++i) {
        if (sortedPatients[i].getPatientId() == patientId) {
            position = static_cast<int>(i);
            break;
        }
    }
    
    if (position == -1) {
        return -1;
    }
    
    // Estimate wait time based on position and triage level
    int baseWaitTime = 0;
    
    switch (targetPatient.getTriageLevel()) {
        case TriageLevel::IMMEDIATE:
            baseWaitTime = 5;    // 5 minutes per critical patient ahead
            break;
        case TriageLevel::URGENT:
            baseWaitTime = 10;   // 10 minutes per urgent patient ahead
            break;
        case TriageLevel::DELAYED:
            baseWaitTime = 20;   // 20 minutes per delayed patient ahead
            break;
        case TriageLevel::MINIMAL:
            baseWaitTime = 30;   // 30 minutes per minimal patient ahead
            break;
    }
    
    return position * baseWaitTime;
}

std::vector<Patient> EmergencySorter::getOverduePatients() {
    std::vector<Patient> allPatients = databaseManager->loadAllPatients();
    std::vector<Patient> overduePatients;
    time_t now = time(nullptr);
    
    for (const auto& patient : allPatients) {
        double waitMinutes = difftime(now, patient.getArrivalTime()) / 60.0;
        int maxWaitTime = 0;
        
        switch (patient.getTriageLevel()) {
            case TriageLevel::IMMEDIATE: maxWaitTime = 15; break;   // 15 minutes max
            case TriageLevel::URGENT: maxWaitTime = 60; break;      // 1 hour max
            case TriageLevel::DELAYED: maxWaitTime = 240; break;    // 4 hours max
            case TriageLevel::MINIMAL: maxWaitTime = 480; break;    // 8 hours max
        }
        
        if (waitMinutes > maxWaitTime) {
            overduePatients.push_back(patient);
        }
    }
    
    return overduePatients;
}

void EmergencySorter::setSortingCriteria(const SortingCriteria& newCriteria) {
    criteria = newCriteria;
}

SortingCriteria EmergencySorter::getSortingCriteria() const {
    return criteria;
}

void EmergencySorter::handleCodeBlue() {
    std::cout << "\n=== CODE BLUE ACTIVATED ===" << std::endl;
    std::cout << "Prioritizing all critical patients immediately!" << std::endl;
    
    std::vector<Patient> criticalPatients = getPatientsByTriage(TriageLevel::IMMEDIATE);
    
    if (criticalPatients.empty()) {
        std::cout << "No critical patients currently in the system." << std::endl;
        return;
    }
    
    std::cout << "CRITICAL PATIENTS REQUIRING IMMEDIATE ATTENTION:" << std::endl;
    for (size_t i = 0; i < criticalPatients.size(); ++i) {
        const auto& patient = criticalPatients[i];
        std::cout << (i + 1) << ". ID:" << patient.getPatientId() 
                  << " - " << patient.getName()
                  << " (Emergency Score: " << calculateEmergencyScore(patient) << ")" << std::endl;
    }
    
    // Temporarily modify sorting to prioritize critical patients
    SortingCriteria codeBlueCriteria;
    codeBlueCriteria.usePriorityScore = true;
    codeBlueCriteria.useTriageLevel = true;
    codeBlueCriteria.useArrivalTime = false;
    codeBlueCriteria.useAge = false;
    codeBlueCriteria.useVitalSigns = true;
    
    setSortingCriteria(codeBlueCriteria);
}

void EmergencySorter::handleMassCasualty(int patientCount) {
    std::cout << "\n=== MASS CASUALTY INCIDENT ===" << std::endl;
    std::cout << "Optimizing triage for " << patientCount << " incoming patients..." << std::endl;
    
    // Modify criteria for mass casualty (focus on immediate life-threatening conditions only)
    SortingCriteria massCasualtyCriteria;
    massCasualtyCriteria.usePriorityScore = true;
    massCasualtyCriteria.useTriageLevel = true;
    massCasualtyCriteria.useArrivalTime = false;  // Ignore arrival time
    massCasualtyCriteria.useAge = false;          // Age less important in mass casualty
    massCasualtyCriteria.useVitalSigns = true;    // Focus on vital signs
    
    setSortingCriteria(massCasualtyCriteria);
    
    // Re-triage all existing patients with new criteria
    retriageAllPatients();
    
    std::cout << "Triage system optimized for mass casualty incident." << std::endl;
    std::cout << "Focus: Immediate life-threatening conditions only." << std::endl;
}

void EmergencySorter::optimizeForCurrentLoad() {
    int totalPatients = databaseManager->getPatientCount();
    DatabaseStats stats = databaseManager->getStatistics();
    
    std::cout << "\n=== OPTIMIZING FOR CURRENT LOAD ===" << std::endl;
    std::cout << "Current patient load: " << totalPatients << std::endl;
    
    SortingCriteria optimizedCriteria;
    
    if (totalPatients > 50) {
        // High load - focus on critical cases only
        std::cout << "High patient load detected - optimizing for critical cases only." << std::endl;
        optimizedCriteria.usePriorityScore = true;
        optimizedCriteria.useTriageLevel = true;
        optimizedCriteria.useVitalSigns = true;
        optimizedCriteria.useArrivalTime = false;
        optimizedCriteria.useAge = false;
    } else if (stats.criticalPatients > 5) {
        // Many critical cases - prioritize them
        std::cout << "Multiple critical cases - optimizing for emergency care." << std::endl;
        optimizedCriteria.usePriorityScore = true;
        optimizedCriteria.useTriageLevel = true;
        optimizedCriteria.useVitalSigns = true;
        optimizedCriteria.useArrivalTime = false;
        optimizedCriteria.useAge = true;  // Consider age for critical cases
    } else if (totalPatients < 10) {
        // Low load - can be more comprehensive
        std::cout << "Low patient load - using comprehensive sorting." << std::endl;
        optimizedCriteria.usePriorityScore = true;
        optimizedCriteria.useTriageLevel = true;
        optimizedCriteria.useVitalSigns = true;
        optimizedCriteria.useArrivalTime = true;
        optimizedCriteria.useAge = true;
    } else {
        // Normal load - balanced approach
        std::cout << "Normal patient load - using balanced sorting criteria." << std::endl;
        optimizedCriteria = criteria;  // Keep current criteria
    }
    
    setSortingCriteria(optimizedCriteria);
    recalculateAllPriorities();
    
    std::cout << "Optimization complete." << std::endl;
}

void EmergencySorter::updatePatientPriorities() {
    std::vector<Patient> patients = databaseManager->loadAllPatients();
    
    for (auto& patient : patients) {
        // Ensure triage level is current
        TriageLevel currentTriage = determineTriageLevel(patient);
        patient.setTriageLevel(currentTriage);
        
        // Recalculate priority score
        patient.calculatePriorityScore();
        
        // Update in database
        databaseManager->updatePatient(patient);
    }
}
