#include <iostream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

// Simple Qt-like emergency system without Qt dependencies
class SimpleQtEmergencySystem {
private:
    struct SimplePatient {
        int id;
        string name;
        int age;
        string condition;
        int priority;
        
        SimplePatient(int id, string name, int age, string condition, int priority)
            : id(id), name(name), age(age), condition(condition), priority(priority) {}
    };
    
    vector<SimplePatient> patients;
    int nextId;
    
public:
    SimpleQtEmergencySystem() : nextId(1) {}
    
    void addPatient() {
        string name, condition;
        int age, priority;
        
        cout << "\n=== Register New Patient ===\n";
        cout << "Name: ";
        getline(cin, name);
        
        cout << "Age: ";
        cin >> age;
        cin.ignore();
        
        cout << "Condition: ";
        getline(cin, condition);
        
        cout << "Priority (1-10): ";
        cin >> priority;
        
        patients.push_back(SimplePatient(nextId++, name, age, condition, priority));
        cout << "\nPatient registered successfully!\n";
    }
    
    void showPatients() {
        cout << "\n=== Patient List ===\n";
        cout << "ID\tName\t\tAge\tCondition\tPriority\n";
        cout << "----------------------------------------\n";
        
        // Sort by priority (higher first)
        sort(patients.begin(), patients.end(), 
             [](const SimplePatient& a, const SimplePatient& b) {
                 return a.priority > b.priority;
             });
        
        for (const auto& patient : patients) {
            cout << patient.id << "\t" << patient.name << "\t\t" 
                  << patient.age << "\t" << patient.condition << "\t" 
                  << patient.priority << "\n";
        }
    }
    
    void showMenu() {
        cout << "\n=== Emergency Management System ===\n";
        cout << "1. Register New Patient\n";
        cout << "2. Show Patient List\n";
        cout << "3. Search Patient\n";
        cout << "4. Statistics\n";
        cout << "5. Exit\n";
        cout << "Choose: ";
    }
    
    void searchPatient() {
        int id;
        cout << "\nEnter Patient ID: ";
        cin >> id;
        
        for (const auto& patient : patients) {
            if (patient.id == id) {
                cout << "\n=== Patient Data ===\n";
                cout << "Name: " << patient.name << "\n";
                cout << "Age: " << patient.age << "\n";
                cout << "Condition: " << patient.condition << "\n";
                cout << "Priority: " << patient.priority << "\n";
                return;
            }
        }
        cout << "\nPatient not found\n";
    }
    
    void showStatistics() {
        cout << "\n=== Statistics ===\n";
        cout << "Total Patients: " << patients.size() << "\n";
        
        int critical = 0, urgent = 0;
        for (const auto& patient : patients) {
            if (patient.priority >= 8) critical++;
            else if (patient.priority >= 5) urgent++;
        }
        
        cout << "Critical Cases: " << critical << "\n";
        cout << "Urgent Cases: " << urgent << "\n";
        cout << "Stable Cases: " << (patients.size() - critical - urgent) << "\n";
    }
    
    void showWelcomeScreen() {
        cout << "\n";
        cout << "🏥 Emergency Management System 🏥\n";
        cout << "==================================\n";
        cout << "Version: 1.0 (Without Qt - Trial Version)\n";
        cout << "==================================\n";
        cout << "\nNote: This is a trial version that works without Qt.\n";
        cout << "The full version with Qt needs compilation errors fixed.\n\n";
    }
    
    void run() {
        int choice;
        
        // Set Arabic support for console
        system("chcp 65001");
        
        showWelcomeScreen();
        
        while (true) {
            showMenu();
            cin >> choice;
            
            switch (choice) {
                case 1:
                    addPatient();
                    break;
                case 2:
                    showPatients();
                    break;
                case 3:
                    searchPatient();
                    break;
                case 4:
                    showStatistics();
                    break;
                case 5:
                    cout << "\n👋 Thank you for using the system\n";
                    return;
                default:
                    cout << "\n❌ Invalid choice\n";
            }
            
            // Wait for user to see the result
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
};

int main() {
    SimpleQtEmergencySystem system;
    system.run();
    
    return 0;
}
