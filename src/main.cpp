#include "Patient.h"
#include "HardwareDevice.h"
#include "AISymptomAnalyzer.h"
#include "DatabaseManager.h"
#include "EmergencySorter.h"
#include "../gui/include/MainWindow.h"
#include <QApplication>
#include <QMainWindow>
#include <QMessageBox>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// Function declarations
void updatePatientInfo();

class EmergencyManagementSystem {
private:
    DatabaseManager* databaseManager;
    AISymptomAnalyzer* aiAnalyzer;
    EmergencySorter* emergencySorter;
    HardwareDevice* hardwareDevice;
    bool isRunning;
    
public:
    EmergencyManagementSystem() : isRunning(true) {
        databaseManager = new DatabaseManager();
        aiAnalyzer = new AISymptomAnalyzer();
        emergencySorter = new EmergencySorter(databaseManager, aiAnalyzer);
        hardwareDevice = new HardwareDevice();
        
        // Initialize database
        if (!databaseManager->initializeDatabase()) {
            cerr << "Failed to initialize database!" << endl;
            isRunning = false;
        }
    }
    
    ~EmergencyManagementSystem() {
        delete databaseManager;
        delete aiAnalyzer;
        delete emergencySorter;
        delete hardwareDevice;
    }
    
    void run() {
        cout << "========================================" << endl;
        cout << "  HOSPITAL EMERGENCY MANAGEMENT SYSTEM" << endl;
        cout << "========================================" << endl;
        cout << "AI-Powered Triage and Patient Sorting System" << endl;
        cout << "========================================\n" << endl;
        
        while (isRunning) {
            displayMainMenu();
            processUserInput();
        }
        
        cout << "\nThank you for using the Emergency Management System!" << endl;
    }
    
private:
    void displayMainMenu() {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Register New Patient" << endl;
        cout << "2. Measure Vital Signs (Hardware Device)" << endl;
        cout << "3. AI Symptom Analysis" << endl;
        cout << "4. View Patient Queue" << endl;
        cout << "5. Search Patient" << endl;
        cout << "6. Update Patient Information" << endl;
        cout << "7. Triage Operations" << endl;
        cout << "8. Statistics and Reports" << endl;
        cout << "9. Database Operations" << endl;
        cout << "10. Emergency Operations" << endl;
        cout << "0. Exit System" << endl;
        cout << "\nEnter your choice: ";
    }
    
    void processUserInput() {
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: registerNewPatient(); break;
            case 2: measureVitalSigns(); break;
            case 3: performAIAnalysis(); break;
            case 4: viewPatientQueue(); break;
            case 5: searchPatient(); break;
            case 6: updatePatientInfo(); break;
            case 7: triageOperations(); break;
            case 8: statisticsAndReports(); break;
            case 9: databaseOperations(); break;
            case 10: emergencyOperations(); break;
            case 0: isRunning = false; break;
            default:
                cout << "Invalid choice! Please try again." << endl;
                break;
        }
    }
    
    void registerNewPatient() {
        cout << "\n=== REGISTER NEW PATIENT ===" << endl;
        
        string name, gender;
        int age;
        
        cout << "Enter patient name: ";
        getline(cin, name);
        
        cout << "Enter patient age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        cout << "Enter patient gender: ";
        getline(cin, gender);
        
        int patientId = databaseManager->getNextPatientId();
        Patient patient(patientId, name, age, gender);
        
        // Ask for initial symptoms
        cout << "\nDoes the patient have any symptoms? (y/n): ";
        char hasSymptoms;
        cin >> hasSymptoms;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (hasSymptoms == 'y' || hasSymptoms == 'Y') {
            cout << "Enter symptoms (separate with commas): ";
            string symptomsInput;
            getline(cin, symptomsInput);
            
            // Process symptoms
            stringstream ss(symptomsInput);
            string symptom;
            while (getline(ss, symptom, ',')) {
                // Remove leading/trailing spaces
                symptom.erase(0, symptom.find_first_not_of(' '));
                symptom.erase(symptom.find_last_not_of(' ') + 1);
                
                cout << "Severity of '" << symptom << "' (1-10): ";
                int severity;
                cin >> severity;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                patient.addSymptom(symptom, severity);
            }
        }
        
        // Perform initial triage
        emergencySorter->triageNewPatient(patient);
        
        // Save patient
        if (databaseManager->savePatient(patient)) {
            cout << "\n✓ Patient registered successfully!" << endl;
            patient.displayPatientInfo();
        } else {
            cout << "\n✗ Failed to register patient!" << endl;
        }
    }
    
    void measureVitalSigns() {
        cout << "\n=== MEASURE VITAL SIGNS ===" << endl;
        
        cout << "Available devices:" << endl;
        cout << "1. Connect to hardware device" << endl;
        cout << "2. Simulate readings for testing" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        VitalSigns readings;
        
        if (choice == 1) {
            if (!hardwareDevice->isDeviceConnected()) {
                if (!hardwareDevice->connect()) {
                    return;
                }
            }
            
            readings = hardwareDevice->measureVitalSigns();
        } else if (choice == 2) {
            cout << "\nSelect simulation type:" << endl;
            cout << "1. Normal readings" << endl;
            cout << "2. Hypertension" << endl;
            cout << "3. Low blood pressure" << endl;
            cout << "4. Low oxygen" << endl;
            cout << "5. Fever" << endl;
            cout << "6. Critical condition" << endl;
            cout << "Enter choice: ";
            
            int simChoice;
            cin >> simChoice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            string condition;
            switch (simChoice) {
                case 1: condition = "normal"; break;
                case 2: condition = "hypertension"; break;
                case 3: condition = "hypotension"; break;
                case 4: condition = "hypoxia"; break;
                case 5: condition = "fever"; break;
                case 6: condition = "critical"; break;
                default: condition = "normal"; break;
            }
            
            readings = hardwareDevice->simulateAbnormalVitalSigns(condition);
        } else {
            cout << "Invalid choice!" << endl;
            return;
        }
        
        cout << "\n=== VITAL SIGNS RESULTS ===" << endl;
        cout << "Blood Pressure: " << readings.bloodPressureSystolic << "/" 
                  << readings.bloodPressureDiastolic << " mmHg" << endl;
        cout << "Oxygen Level: " << fixed << setprecision(1) 
                  << readings.oxygenLevel << "%" << endl;
        cout << "Temperature: " << fixed << setprecision(1) 
                  << readings.temperature << "°C" << endl;
        
        // Ask if user wants to update a patient with these readings
        cout << "\nUpdate a patient with these readings? (y/n): ";
        char update;
        cin >> update;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (update == 'y' || update == 'Y') {
            cout << "Enter patient ID: ";
            int patientId;
            cin >> patientId;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            Patient patient = databaseManager->loadPatient(patientId);
            if (patient.getPatientId() != -1) {
                patient.setVitalSigns(readings);
                emergencySorter->triageNewPatient(patient);
                cout << "Patient updated with new vital signs." << endl;
            } else {
                cout << "Patient not found!" << endl;
            }
        }
    }
    
    void performAIAnalysis() {
        cout << "\n=== AI SYMPTOM ANALYSIS ===" << endl;
        
        cout << "1. Analyze existing patient" << endl;
        cout << "2. Interactive symptom analysis" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) {
            cout << "Enter patient ID: ";
            int patientId;
            cin >> patientId;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            Patient patient = databaseManager->loadPatient(patientId);
            if (patient.getPatientId() != -1) {
                DiagnosticResult result = aiAnalyzer->analyzePatient(patient);
                aiAnalyzer->displayDiagnosticResult(result);
                
                patient.setAIDiagnosis(result.primaryCondition);
                emergencySorter->triageNewPatient(patient);
                
                cout << "\nPatient updated with AI diagnosis." << endl;
            } else {
                cout << "Patient not found!" << endl;
            }
        } else if (choice == 2) {
            string responses = aiAnalyzer->askPatientQuestions();
            vector<string> symptoms = aiAnalyzer->processPatientResponses(responses);
            
            cout << "\nEnter vital signs (press Enter to skip each):" << endl;
            VitalSigns vitals = {0, 0, 0, 0, time(nullptr)};
            
            cout << "Blood Pressure Systolic: ";
            string input;
            getline(cin, input);
            if (!input.empty()) vitals.bloodPressureSystolic = stod(input);
            
            cout << "Blood Pressure Diastolic: ";
            getline(cin, input);
            if (!input.empty()) vitals.bloodPressureDiastolic = stod(input);
            
            cout << "Oxygen Level: ";
            getline(cin, input);
            if (!input.empty()) vitals.oxygenLevel = stod(input);
            
            cout << "Temperature: ";
            getline(cin, input);
            if (!input.empty()) vitals.temperature = stod(input);
            
            DiagnosticResult result = aiAnalyzer->analyzeSymptoms(symptoms, vitals);
            aiAnalyzer->displayDiagnosticResult(result);
        }
    }
    
    void viewPatientQueue() {
        cout << "\n=== PATIENT QUEUE ===" << endl;
        
        cout << "1. View sorted queue" << endl;
        cout << "2. View by triage level" << endl;
        cout << "3. View waiting times" << endl;
        cout << "4. View next patient" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: emergencySorter->displaySortedQueue(); break;
            case 2: emergencySorter->displayTriageBreakdown(); break;
            case 3: emergencySorter->displayWaitingTimes(); break;
            case 4: {
                Patient next = emergencySorter->getNextPatient();
                if (next.getPatientId() != -1) {
                    cout << "\nNext patient in queue:" << endl;
                    next.displayPatientInfo();
                } else {
                    cout << "No patients in queue." << endl;
                }
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    }
    
    void searchPatient() {
        cout << "\n=== SEARCH PATIENT ===" << endl;
        
        cout << "1. Search by ID" << endl;
        cout << "2. Search by name" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 1) {
            cout << "Enter patient ID: ";
            int patientId;
            cin >> patientId;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            Patient patient = databaseManager->loadPatient(patientId);
            if (patient.getPatientId() != -1) {
                patient.displayPatientInfo();
            } else {
                cout << "Patient not found!" << endl;
            }
        } else if (choice == 2) {
            cout << "Enter patient name: ";
            string name;
            getline(cin, name);
            
            vector<Patient> patients = databaseManager->searchPatientsByName(name);
            if (!patients.empty()) {
                cout << "\nFound " << patients.size() << " patients:" << endl;
                for (const auto& patient : patients) {
                    cout << "ID: " << patient.getPatientId() 
                              << ", Name: " << patient.getName()
                              << ", Triage: " << patient.getTriageLevelString() << endl;
                }
                
                cout << "\nEnter patient ID to view details (0 to skip): ";
                int patientId;
                cin >> patientId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (patientId > 0) {
                    Patient patient = databaseManager->loadPatient(patientId);
                    if (patient.getPatientId() != -1) {
                        patient.displayPatientInfo();
                    }
                }
            } else {
                cout << "No patients found with that name." << endl;
            }
        }
    }
    
    void updatePatient() {
        cout << "\n=== UPDATE PATIENT ===" << endl;
        
        cout << "Enter patient ID: ";
        int patientId;
        cin >> patientId;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        Patient patient = databaseManager->loadPatient(patientId);
        if (patient.getPatientId() == -1) {
            cout << "Patient not found!" << endl;
            return;
        }
        
        cout << "\nCurrent patient information:" << endl;
        patient.displayPatientInfo();
        
        cout << "\nWhat would you like to update?" << endl;
        cout << "1. Add symptoms" << endl;
        cout << "2. Update vital signs" << endl;
        cout << "3. Re-triage patient" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                cout << "Enter new symptoms (separate with commas): ";
                string symptomsInput;
                getline(cin, symptomsInput);
                
                stringstream ss(symptomsInput);
                string symptom;
                while (getline(ss, symptom, ',')) {
                    symptom.erase(0, symptom.find_first_not_of(' '));
                    symptom.erase(symptom.find_last_not_of(' ') + 1);
                    
                    cout << "Severity of '" << symptom << "' (1-10): ";
                    int severity;
                    cin >> severity;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    
                    patient.addSymptom(symptom, severity);
                }
                break;
            }
            case 2: {
                VitalSigns vitals = patient.getVitalSigns();
                
                cout << "Current BP: " << vitals.bloodPressureSystolic 
                          << "/" << vitals.bloodPressureDiastolic << endl;
                cout << "New BP Systolic (Enter to keep current): ";
                string input;
                getline(cin, input);
                if (!input.empty()) vitals.bloodPressureSystolic = stod(input);
                
                cout << "New BP Diastolic (Enter to keep current): ";
                getline(cin, input);
                if (!input.empty()) vitals.bloodPressureDiastolic = stod(input);
                
                cout << "Current O2: " << vitals.oxygenLevel << "%" << endl;
                cout << "New O2 Level (Enter to keep current): ";
                getline(cin, input);
                if (!input.empty()) vitals.oxygenLevel = stod(input);
                
                cout << "Current Temp: " << vitals.temperature << "°C" << endl;
                cout << "New Temperature (Enter to keep current): ";
                getline(cin, input);
                if (!input.empty()) vitals.temperature = stod(input);
                
                patient.setVitalSigns(vitals);
                break;
            }
            case 3: {
                emergencySorter->triageNewPatient(patient);
                cout << "Patient re-triaged successfully." << endl;
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
                return;
        }
        
        if (databaseManager->updatePatient(patient)) {
            cout << "Patient updated successfully!" << endl;
        } else {
            cout << "Failed to update patient!" << endl;
        }
    }
    
    void triageOperations() {
        cout << "\n=== TRIAGE OPERATIONS ===" << endl;
        
        cout << "1. Re-triage all patients" << endl;
        cout << "2. Update single patient triage" << endl;
        cout << "3. Recalculate all priorities" << endl;
        cout << "4. View overdue patients" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                emergencySorter->retriageAllPatients();
                break;
            case 2: {
                cout << "Enter patient ID: ";
                int patientId;
                cin >> patientId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                emergencySorter->updatePatientTriage(patientId);
                break;
            }
            case 3:
                emergencySorter->recalculateAllPriorities();
                break;
            case 4: {
                vector<Patient> overdue = emergencySorter->getOverduePatients();
                if (overdue.empty()) {
                    cout << "No overdue patients." << endl;
                } else {
                    cout << "Overdue patients:" << endl;
                    for (const auto& patient : overdue) {
                        cout << "ID: " << patient.getPatientId()
                                  << ", Name: " << patient.getName()
                                  << ", Triage: " << patient.getTriageLevelString() << endl;
                    }
                }
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    }
    
    void statisticsAndReports() {
        cout << "\n=== STATISTICS AND REPORTS ===" << endl;
        
        cout << "1. View statistics" << endl;
        cout << "2. Generate report" << endl;
        cout << "3. Export to CSV" << endl;
        cout << "4. Import from CSV" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                databaseManager->displayStatistics();
                break;
            case 2: {
                string report = databaseManager->generateReport();
                cout << report << endl;
                break;
            }
            case 3: {
                cout << "Enter filename: ";
                string filename;
                getline(cin, filename);
                databaseManager->exportToCSV(filename);
                break;
            }
            case 4: {
                cout << "Enter filename: ";
                string filename;
                getline(cin, filename);
                databaseManager->importFromCSV(filename);
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    }
    
    void databaseOperations() {
        cout << "\n=== DATABASE OPERATIONS ===" << endl;
        
        cout << "1. View all patients" << endl;
        cout << "2. Delete patient" << endl;
        cout << "3. Backup database" << endl;
        cout << "4. Restore database" << endl;
        cout << "5. Clear all data" << endl;
        cout << "6. Compact database" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                databaseManager->displayAllPatients();
                break;
            case 2: {
                cout << "Enter patient ID to delete: ";
                int patientId;
                cin >> patientId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Are you sure? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    if (databaseManager->deletePatient(patientId)) {
                        cout << "Patient deleted successfully." << endl;
                    } else {
                        cout << "Failed to delete patient." << endl;
                    }
                }
                break;
            }
            case 3: {
                cout << "Enter backup path: ";
                string path;
                getline(cin, path);
                if (databaseManager->backupDatabase(path)) {
                    cout << "Database backed up successfully." << endl;
                } else {
                    cout << "Backup failed." << endl;
                }
                break;
            }
            case 4: {
                cout << "Enter restore path: ";
                string path;
                getline(cin, path);
                if (databaseManager->restoreDatabase(path)) {
                    cout << "Database restored successfully." << endl;
                } else {
                    cout << "Restore failed." << endl;
                }
                break;
            }
            case 5: {
                cout << "Are you sure you want to clear all data? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    databaseManager->clearAllData();
                    cout << "All data cleared." << endl;
                }
                break;
            }
            case 6:
                databaseManager->compactDatabase();
                cout << "Database compacted." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    }
    
    void emergencyOperations() {
        cout << "\n=== EMERGENCY OPERATIONS ===" << endl;
        
        cout << "1. Code Blue (Critical Patient Alert)" << endl;
        cout << "2. Mass Casualty Incident" << endl;
        cout << "3. Optimize for Current Load" << endl;
        cout << "4. View Top Priority Patients" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                emergencySorter->handleCodeBlue();
                break;
            case 2: {
                cout << "Enter expected number of patients: ";
                int patientCount;
                cin >> patientCount;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                emergencySorter->handleMassCasualty(patientCount);
                break;
            }
            case 3:
                emergencySorter->optimizeForCurrentLoad();
                break;
            case 4: {
                cout << "Enter number of top patients to view: ";
                int count;
                cin >> count;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                vector<Patient> topPatients = emergencySorter->getTopPriorityPatients(count);
                if (!topPatients.empty()) {
                    cout << "\nTop " << count << " Priority Patients:" << endl;
                    for (size_t i = 0; i < topPatients.size(); ++i) {
                        const auto& patient = topPatients[i];
                        cout << (i + 1) << ". ID:" << patient.getPatientId()
                                  << " - " << patient.getName()
                                  << " (Priority: " << patient.getPriorityScore() << ")"
                                  << " [" << patient.getTriageLevelString() << "]" << endl;
                    }
                } else {
                    cout << "No patients in the system." << endl;
                }
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    }
};

void updatePatientInfo() {
    cout << "\n=== Update Patient Information ===" << endl;
    cout << "Enter patient ID to update: ";
    int patientId;
    cin >> patientId;
    
    DatabaseManager db;
    Patient patient = db.loadPatient(patientId);
    
    if (patient.getPatientId() == -1) {
        cout << "Patient not found!" << endl;
        return;
    }
    
    cout << "Current patient information:" << endl;
    cout << "Name: " << patient.getName() << endl;
    cout << "Age: " << patient.getAge() << endl;
    cout << "Gender: " << patient.getGender() << endl;
    
    cout << "\nEnter new information (press Enter to keep current):" << endl;
    
    string input;
    cout << "Name [" << patient.getName() << "]: ";
    cin.ignore();
    getline(cin, input);
    if (!input.empty()) {
        patient.setName(input);
    }
    
    cout << "Age [" << patient.getAge() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        patient.setAge(stoi(input));
    }
    
    cout << "Gender [" << patient.getGender() << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        patient.setGender(input);
    }
    
    if (db.updatePatient(patient)) {
        cout << "Patient information updated successfully!" << endl;
    } else {
        cout << "Failed to update patient information!" << endl;
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    try {
        MainWindow window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "System Error", 
            QString("Fatal error occurred: %1").arg(e.what()));
        return 1;
    }
}
