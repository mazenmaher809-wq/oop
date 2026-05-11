// DatabaseManager implementation
#include "DatabaseManager.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

DatabaseManager::DatabaseManager(const std::string& dbPath) 
    : databasePath(dbPath) {
    
    // بنقول للبرنامج يعمل فولدر اسمه data في نفس مكان البرنامج
    patientDataFile = "patients.dat";
    statsFile = "stats.dat";
    logFile = "activity.log";
    
    std::ofstream file(patientDataFile, std::ios::app); 
    file.close(); // بنجبره يعمل الملف لو مش موجود
}

bool DatabaseManager::createDirectory(const std::string& path) {
    try {
        return fs::create_directories(path);
    } catch (const std::exception& e) {
        std::cerr << "Error creating directory: " << e.what() << std::endl;
        return false;
    }
}

void DatabaseManager::logActivity(const std::string& activity) {
    std::ofstream log(logFile, std::ios::app);
    if (log.is_open()) {
        time_t now = time(nullptr);
        char timestamp[26];
        ctime_s(timestamp, sizeof(timestamp), &now);
        // Remove newline from timestamp
        timestamp[24] = '\0';
        log << "[" << timestamp << "] " << activity << std::endl;
        log.close();
    }
}

bool DatabaseManager::fileExists(const std::string& filename) {
    return fs::exists(filename);
}

bool DatabaseManager::initializeDatabase() {
    // Try to create database directory with robust error handling
    try {
        if (!createDirectory(databasePath)) {
            std::cerr << "Failed to create database directory: " << databasePath 
                      << ". Using current directory instead." << std::endl;
            // Fallback to current directory
            databasePath = "./";
            patientDataFile = "patients.dat";
            statsFile = "stats.dat";
            logFile = "activity.log";
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception creating database directory: " << e.what() 
                  << ". Using current directory instead." << std::endl;
        // Fallback to current directory
        databasePath = "./";
        patientDataFile = "patients.dat";
        statsFile = "stats.dat";
        logFile = "activity.log";
    }
    
    // Create empty files if they don't exist
    if (!fileExists(patientDataFile)) {
        std::ofstream file(patientDataFile);
        file.close();
        logActivity("Database initialized - patient data file created");
    }
    
    if (!fileExists(statsFile)) {
        DatabaseStats stats = {0, 0, 0, 0, 0, 0};
        std::ofstream file(statsFile, std::ios::binary);
        file.write(reinterpret_cast<const char*>(&stats), sizeof(stats));
        file.close();
        logActivity("Database initialized - statistics file created");
    }
    
    if (!fileExists(logFile)) {
        std::ofstream file(logFile);
        file.close();
        logActivity("Database initialized - log file created");
    }
    
    return true;
}

bool DatabaseManager::savePatient(const Patient& patient) {
    std::ofstream file(patientDataFile, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open patient data file for writing!" << std::endl;
        return false;
    }
    
    std::string patientData = patient.serializeForDatabase();
    file << patientData << std::endl;
    file.close();
    
    logActivity("Patient saved: ID " + std::to_string(patient.getPatientId()) + " - " + patient.getName());
    updateStatistics();
    
    return true;
}

Patient DatabaseManager::loadPatient(int patientId) {
    std::ifstream file(patientDataFile);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open patient data file for reading!" << std::endl;
        return Patient(-1, "", 0, ""); // Return invalid patient
    }
    
    std::string line;
    while (std::getline(file, line)) {
        Patient tempPatient(-1, "", 0, "");
        tempPatient.deserializeFromDatabase(line);
        
        if (tempPatient.getPatientId() == patientId) {
            file.close();
            logActivity("Patient loaded: ID " + std::to_string(patientId));
            return tempPatient;
        }
    }
    
    file.close();
    logActivity("Patient not found: ID " + std::to_string(patientId));
    return Patient(-1, "", 0, ""); // Return invalid patient if not found
}

std::vector<Patient> DatabaseManager::loadAllPatients() {
    std::vector<Patient> patients;
    std::ifstream file(patientDataFile);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open patient data file for reading!" << std::endl;
        return patients;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Patient patient(-1, "", 0, "");
            patient.deserializeFromDatabase(line);
            if (patient.getPatientId() != -1) {
                patients.push_back(patient);
            }
        }
    }
    
    file.close();
    logActivity("Loaded " + std::to_string(patients.size()) + " patients from database");
    
    return patients;
}

bool DatabaseManager::updatePatient(const Patient& patient) {
    std::vector<Patient> patients = loadAllPatients();
    bool found = false;
    
    for (auto& existingPatient : patients) {
        if (existingPatient.getPatientId() == patient.getPatientId()) {
            existingPatient = patient;
            found = true;
            break;
        }
    }
    
    if (!found) {
        logActivity("Update failed: Patient ID " + std::to_string(patient.getPatientId()) + " not found");
        return false;
    }
    
    // Rewrite the entire file with updated data
    std::ofstream file(patientDataFile, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open patient data file for writing!" << std::endl;
        return false;
    }
    
    for (const auto& p : patients) {
        file << p.serializeForDatabase() << std::endl;
    }
    
    file.close();
    logActivity("Patient updated: ID " + std::to_string(patient.getPatientId()));
    updateStatistics();
    
    return true;
}

bool DatabaseManager::deletePatient(int patientId) {
    std::vector<Patient> patients = loadAllPatients();
    bool found = false;
    
    auto it = std::remove_if(patients.begin(), patients.end(),
                            [patientId](const Patient& p) { 
                                return p.getPatientId() == patientId; 
                            });
    
    if (it != patients.end()) {
        patients.erase(it, patients.end());
        found = true;
    }
    
    if (!found) {
        logActivity("Delete failed: Patient ID " + std::to_string(patientId) + " not found");
        return false;
    }
    
    // Rewrite the entire file without the deleted patient
    std::ofstream file(patientDataFile, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open patient data file for writing!" << std::endl;
        return false;
    }
    
    for (const auto& p : patients) {
        file << p.serializeForDatabase() << std::endl;
    }
    
    file.close();
    logActivity("Patient deleted: ID " + std::to_string(patientId));
    updateStatistics();
    
    return true;
}

std::vector<Patient> DatabaseManager::getPatientsByTriageLevel(TriageLevel level) {
    std::vector<Patient> allPatients = loadAllPatients();
    std::vector<Patient> filteredPatients;
    
    for (const auto& patient : allPatients) {
        if (patient.getTriageLevel() == level) {
            filteredPatients.push_back(patient);
        }
    }
    
    return filteredPatients;
}

std::vector<Patient> DatabaseManager::getPatientsByPriorityRange(int minPriority, int maxPriority) {
    std::vector<Patient> allPatients = loadAllPatients();
    std::vector<Patient> filteredPatients;
    
    for (const auto& patient : allPatients) {
        int priority = patient.getPriorityScore();
        if (priority >= minPriority && priority <= maxPriority) {
            filteredPatients.push_back(patient);
        }
    }
    
    return filteredPatients;
}

std::vector<Patient> DatabaseManager::searchPatientsByName(const std::string& name) {
    std::vector<Patient> allPatients = loadAllPatients();
    std::vector<Patient> matchingPatients;
    
    std::string searchName = name;
    std::transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);
    
    for (const auto& patient : allPatients) {
        std::string patientName = patient.getName();
        std::transform(patientName.begin(), patientName.end(), patientName.begin(), ::tolower);
        
        if (patientName.find(searchName) != std::string::npos) {
            matchingPatients.push_back(patient);
        }
    }
    
    return matchingPatients;
}

Patient DatabaseManager::getNextPatientInQueue() {
    std::vector<Patient> sortedPatients = getSortedPatientsByPriority();
    
    if (!sortedPatients.empty()) {
        logActivity("Retrieved next patient in queue: ID " + 
                   std::to_string(sortedPatients[0].getPatientId()));
        return sortedPatients[0];
    }
    
    return Patient(-1, "", 0, ""); // Return invalid patient if no patients
}

DatabaseStats DatabaseManager::getStatistics() {
    DatabaseStats stats = {0, 0, 0, 0, 0, 0};
    
    std::ifstream file(statsFile, std::ios::binary);
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&stats), sizeof(stats));
        file.close();
    }
    
    // If stats file is empty or corrupted, recalculate
    if (stats.totalPatients == 0) {
        updateStatistics();
        return getStatistics();
    }
    
    return stats;
}

void DatabaseManager::displayStatistics() {
    DatabaseStats stats = getStatistics();
    
    std::cout << "\n=== Hospital Emergency Statistics ===" << std::endl;
    std::cout << "Total Patients: " << stats.totalPatients << std::endl;
    std::cout << "Critical (Red): " << stats.criticalPatients << std::endl;
    std::cout << "Urgent (Orange): " << stats.urgentPatients << std::endl;
    std::cout << "Delayed (Yellow): " << stats.delayedPatients << std::endl;
    std::cout << "Minimal (Green): " << stats.minimalPatients << std::endl;
    std::cout << "Average Wait Time: " << stats.averageWaitTime << " minutes" << std::endl;
}

std::string DatabaseManager::generateReport() {
    DatabaseStats stats = getStatistics();
    std::vector<Patient> patients = loadAllPatients();
    
    std::stringstream report;
    report << "EMERGENCY DEPARTMENT REPORT\n";
    report << "============================\n\n";
    std::time_t now = std::time(nullptr);
report << "Generated: " << std::ctime(&now);
    report << "Total Patients: " << stats.totalPatients << "\n\n";
    
    report << "TRIAGE BREAKDOWN:\n";
    report << "Critical (Red): " << stats.criticalPatients << " patients\n";
    report << "Urgent (Orange): " << stats.urgentPatients << " patients\n";
    report << "Delayed (Yellow): " << stats.delayedPatients << " patients\n";
    report << "Minimal (Green): " << stats.minimalPatients << " patients\n\n";
    
    report << "CURRENT QUEUE (Top 10):\n";
    std::vector<Patient> sortedPatients = getSortedPatientsByPriority();
    int displayCount = std::min(10, static_cast<int>(sortedPatients.size()));
    
    for (int i = 0; i < displayCount; ++i) {
        const auto& patient = sortedPatients[i];
        report << i+1 << ". ID:" << patient.getPatientId() 
               << " - " << patient.getName()
               << " (" << patient.getTriageLevelString() << ")"
               << " Priority: " << patient.getPriorityScore() << "\n";
    }
    
    return report.str();
}

void DatabaseManager::exportToCSV(const std::string& filename) {
    std::vector<Patient> patients = loadAllPatients();
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create CSV file!" << std::endl;
        return;
    }
    
    // CSV header
    file << "Patient ID,Name,Age,Gender,Triage Level,Priority Score,"
         << "Blood Pressure (Systolic),Blood Pressure (Diastolic),"
         << "Oxygen Level,Temperature,AI Diagnosis,Symptoms\n";
    
    // Patient data
    for (const auto& patient : patients) {
        file << patient.getPatientId() << ","
             << patient.getName() << ","
             << patient.getAge() << ","
             << patient.getGender() << ","
             << patient.getTriageLevelString() << ","
             << patient.getPriorityScore() << ",";
        
        VitalSigns vitals = patient.getVitalSigns();
        file << vitals.bloodPressureSystolic << ","
             << vitals.bloodPressureDiastolic << ","
             << vitals.oxygenLevel << ","
             << vitals.temperature << ","
             << patient.getAIDiagnosis() << ",";
        
        // Combine symptoms
        std::string symptomStr;
        for (const auto& symptom : patient.getSymptoms()) {
            if (!symptomStr.empty()) symptomStr += "; ";
            symptomStr += symptom.description;
        }
        file << symptomStr << "\n";
    }
    
    file.close();
    logActivity("Data exported to CSV: " + filename);
    std::cout << "Data successfully exported to " << filename << std::endl;
}

void DatabaseManager::importFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open CSV file for import!" << std::endl;
        return;
    }
    
    std::string line;
    int importedCount = 0;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> fields;
        
        while (std::getline(ss, field, ',')) {
            fields.push_back(field);
        }
        
        if (fields.size() >= 12) {
            try {
                int id = std::stoi(fields[0]);
                std::string name = fields[1];
                int age = std::stoi(fields[2]);
                std::string gender = fields[3];
                
                Patient patient(id, name, age, gender);
                
                // Set vital signs
                VitalSigns vitals;
                vitals.bloodPressureSystolic = std::stod(fields[5]);
                vitals.bloodPressureDiastolic = std::stod(fields[6]);
                vitals.oxygenLevel = std::stod(fields[7]);
                vitals.temperature = std::stod(fields[8]);
                vitals.timestamp = time(nullptr);
                patient.setVitalSigns(vitals);
                
                // Set AI diagnosis
                patient.setAIDiagnosis(fields[9]);
                
                // Add symptoms (if present)
                if (fields.size() > 11 && !fields[11].empty()) {
                    std::stringstream symptomStream(fields[11]);
                    std::string symptom;
                    while (std::getline(symptomStream, symptom, ';')) {
                        patient.addSymptom(symptom, 5); // Default severity
                    }
                }
                
                patient.calculatePriorityScore();
                
                if (savePatient(patient)) {
                    importedCount++;
                }
            } catch (const std::exception& e) {
                std::cerr << "Error importing patient: " << e.what() << std::endl;
            }
        }
    }
    
    file.close();
    logActivity("Imported " + std::to_string(importedCount) + " patients from CSV");
    std::cout << "Successfully imported " << importedCount << " patients from " << filename << std::endl;
}

bool DatabaseManager::backupDatabase(const std::string& backupPath) {
    try {
        if (!createDirectory(backupPath)) {
            return false;
        }
        
        std::string timestamp = std::to_string(time(nullptr));
        std::string backupPatientFile = backupPath + "patients_" + timestamp + ".dat";
        std::string backupStatsFile = backupPath + "stats_" + timestamp + ".dat";
        std::string backupLogFile = backupPath + "activity_" + timestamp + ".log";
        
        // Copy files
        fs::copy_file(patientDataFile, backupPatientFile);
        fs::copy_file(statsFile, backupStatsFile);
        fs::copy_file(logFile, backupLogFile);
        
        logActivity("Database backed up to: " + backupPath);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Backup failed: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::restoreDatabase(const std::string& backupPath) {
    try {
        std::string restorePatientFile = backupPath + "patients.dat";
        std::string restoreStatsFile = backupPath + "stats.dat";
        std::string restoreLogFile = backupPath + "activity.log";
        
        if (fs::exists(restorePatientFile) && fs::exists(restoreStatsFile)) {
            fs::copy_file(restorePatientFile, patientDataFile, fs::copy_options::overwrite_existing);
            fs::copy_file(restoreStatsFile, statsFile, fs::copy_options::overwrite_existing);
            if (fs::exists(restoreLogFile)) {
                fs::copy_file(restoreLogFile, logFile, fs::copy_options::overwrite_existing);
            }
            
            logActivity("Database restored from: " + backupPath);
            return true;
        }
    } catch (const std::exception& e) {
        std::cerr << "Restore failed: " << e.what() << std::endl;
    }
    
    return false;
}

void DatabaseManager::clearAllData() {
    std::ofstream patientFile(patientDataFile, std::ios::trunc);
    patientFile.close();
    
    DatabaseStats stats = {0, 0, 0, 0, 0, 0};
    std::ofstream statsFileObj(statsFile, std::ios::binary);
    statsFileObj.write(reinterpret_cast<const char*>(&stats), sizeof(stats));
    statsFileObj.close();
    
    logActivity("All database data cleared");
}

void DatabaseManager::compactDatabase() {
    std::vector<Patient> patients = loadAllPatients();
    
    // Remove any invalid patients
    patients.erase(std::remove_if(patients.begin(), patients.end(),
                                 [](const Patient& p) { return p.getPatientId() == -1; }),
                  patients.end());
    
    // Rewrite the file with only valid patients
    std::ofstream file(patientDataFile, std::ios::trunc);
    for (const auto& patient : patients) {
        file << patient.serializeForDatabase() << std::endl;
    }
    file.close();
    
    logActivity("Database compacted - removed invalid entries");
}

int DatabaseManager::getNextPatientId() {
    std::vector<Patient> patients = loadAllPatients();
    
    if (patients.empty()) {
        return 1;
    }
    
    int maxId = 0;
    for (const auto& patient : patients) {
        if (patient.getPatientId() > maxId) {
            maxId = patient.getPatientId();
        }
    }
    
    return maxId + 1;
}

bool DatabaseManager::isPatientExists(int patientId) {
    Patient patient = loadPatient(patientId);
    return patient.getPatientId() != -1;
}

std::vector<Patient> DatabaseManager::getSortedPatientsByPriority() {
    std::vector<Patient> patients = loadAllPatients();
    
    std::sort(patients.begin(), patients.end(),
              [](const Patient& a, const Patient& b) {
                  if (a.getPriorityScore() != b.getPriorityScore()) {
                      return a.getPriorityScore() > b.getPriorityScore();
                  }
                  return a.getArrivalTime() < b.getArrivalTime();
              });
    
    return patients;
}

int DatabaseManager::getPatientCount() {
    std::vector<Patient> patients = loadAllPatients();
    return static_cast<int>(patients.size());
}

void DatabaseManager::updateStatistics() {
    std::vector<Patient> patients = loadAllPatients();
    DatabaseStats stats = {0, 0, 0, 0, 0, 0};
    
    stats.totalPatients = static_cast<int>(patients.size());
    
    for (const auto& patient : patients) {
        switch (patient.getTriageLevel()) {
            case TriageLevel::IMMEDIATE:
                stats.criticalPatients++;
                break;
            case TriageLevel::URGENT:
                stats.urgentPatients++;
                break;
            case TriageLevel::DELAYED:
                stats.delayedPatients++;
                break;
            case TriageLevel::MINIMAL:
                stats.minimalPatients++;
                break;
        }
    }
    
    // Calculate average wait time (simplified calculation)
    if (stats.totalPatients > 0) {
        time_t now = time(nullptr);
        double totalWaitTime = 0;
        
        for (const auto& patient : patients) {
            double waitMinutes = difftime(now, patient.getArrivalTime()) / 60.0;
            totalWaitTime += waitMinutes;
        }
        
        stats.averageWaitTime = static_cast<int>(totalWaitTime / stats.totalPatients);
    }
    
    // Save statistics
    std::ofstream file(statsFile, std::ios::binary);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&stats), sizeof(stats));
        file.close();
    }
}

void DatabaseManager::displayAllPatients() {
    std::vector<Patient> patients = getSortedPatientsByPriority();
    
    if (patients.empty()) {
        std::cout << "No patients in the database." << std::endl;
        return;
    }
    
    std::cout << "\n=== All Patients (Sorted by Priority) ===" << std::endl;
    std::cout << std::left << std::setw(8) << "ID" 
              << std::setw(20) << "Name"
              << std::setw(8) << "Age"
              << std::setw(15) << "Triage"
              << std::setw(10) << "Priority"
              << std::setw(15) << "BP (S/D)"
              << std::setw(10) << "O2%"
              << std::setw(12) << "Temp C" << std::endl;
    std::cout << std::string(100, '-') << std::endl;
    
    for (const auto& patient : patients) {
        VitalSigns vitals = patient.getVitalSigns();
        std::cout << std::left << std::setw(8) << patient.getPatientId()
                  << std::setw(20) << patient.getName()
                  << std::setw(8) << patient.getAge()
                  << std::setw(15) << patient.getTriageLevelString()
                  << std::setw(10) << patient.getPriorityScore()
                  << std::setw(15) << (std::to_string((int)vitals.bloodPressureSystolic) + "/" + std::to_string((int)vitals.bloodPressureDiastolic))
                  << std::setw(10) << vitals.oxygenLevel
                  << std::setw(12) << vitals.temperature << std::endl;
    }
}
