#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "Patient.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct DatabaseStats {
    int totalPatients;
    int criticalPatients;
    int urgentPatients;
    int delayedPatients;
    int minimalPatients;
    int averageWaitTime;
};

class DatabaseManager {
private:
    std::string databasePath;
    std::string patientDataFile;
    std::string statsFile;
    std::string logFile;
    
    bool createDirectory(const std::string& path);
    void logActivity(const std::string& activity);
    bool fileExists(const std::string& filename);
    void updateStatistics();
    
public:
    DatabaseManager(const std::string& dbPath = "database/");
    
    // Database operations
    bool initializeDatabase();
    bool savePatient(const Patient& patient);
    Patient loadPatient(int patientId);
    std::vector<Patient> loadAllPatients();
    bool updatePatient(const Patient& patient);
    bool deletePatient(int patientId);
    
    // Query operations
    std::vector<Patient> getPatientsByTriageLevel(TriageLevel level);
    std::vector<Patient> getPatientsByPriorityRange(int minPriority, int maxPriority);
    std::vector<Patient> searchPatientsByName(const std::string& name);
    Patient getNextPatientInQueue();
    
    // Statistics and reporting
    DatabaseStats getStatistics();
    void displayStatistics();
    std::string generateReport();
    void exportToCSV(const std::string& filename);
    void importFromCSV(const std::string& filename);
    
    // Database maintenance
    bool backupDatabase(const std::string& backupPath);
    bool restoreDatabase(const std::string& backupPath);
    void clearAllData();
    void compactDatabase();
    
    // Utility methods
    int getNextPatientId();
    bool isPatientExists(int patientId);
    std::vector<Patient> getSortedPatientsByPriority();
    void displayAllPatients();
    int getPatientCount();
};

#endif // DATABASEMANAGER_H
