#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

// Simple emergency management system without Qt
class SimpleEmergencySystem {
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
    SimpleEmergencySystem() : nextId(1) {}
    
    void addPatient() {
        string name, condition;
        int age, priority;
        
        cout << "=== Register New Patient ===" << endl;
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
        cout << "Patient registered successfully!" << endl;
    }
    
    void showPatients() {
        cout << endl << "=== Patient List ===" << endl;
        cout << "ID\tName\t\tAge\tCondition\tPriority" << endl;
        cout << "----------------------------------------" << endl;
        
        // Sort by priority
        sort(patients.begin(), patients.end(), 
             [](const SimplePatient& a, const SimplePatient& b) {
                 return a.priority > b.priority;
             });
        
        for (const auto& patient : patients) {
            cout << patient.id << "\t" << patient.name << "\t\t" 
                  << patient.age << "\t" << patient.condition << "\t" 
                  << patient.priority << endl;
        }
    }
    
    void showMenu() {
        cout << endl << "=== Emergency Management System ===" << endl;
        cout << "1. Register New Patient" << endl;
        cout << "2. Show Patient List" << endl;
        cout << "3. Search Patient" << endl;
        cout << "4. Statistics" << endl;
        cout << "5. Exit" << endl;
        cout << "Choose: ";
    }
    
    void searchPatient() {
        int id;
        cout << endl << "Enter Patient ID: ";
        cin >> id;
        
        for (const auto& patient : patients) {
            if (patient.id == id) {
                cout << endl << "=== Patient Data ===" << endl;
                cout << "Name: " << patient.name << endl;
                cout << "Age: " << patient.age << endl;
                cout << "Condition: " << patient.condition << endl;
                cout << "Priority: " << patient.priority << endl;
                return;
            }
        }
        cout << endl << "Patient not found" << endl;
    }
    
    void showStatistics() {
        cout << endl << "=== Statistics ===" << endl;
        cout << "Total Patients: " << patients.size() << endl;
        
        int critical = 0, urgent = 0;
        for (const auto& patient : patients) {
            if (patient.priority >= 8) critical++;
            else if (patient.priority >= 5) urgent++;
        }
        
        cout << "Critical Cases: " << critical << endl;
        cout << "Urgent Cases: " << urgent << endl;
        cout << "Stable Cases: " << (patients.size() - critical - urgent) << endl;
    }
    
    void run() {
        int choice;
        
        // Set Arabic support for console
        system("chcp 65001");
        
        cout << endl << "🏥 Welcome to Emergency Management System 🏥" << endl;
        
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
                    cout << endl << "👋 Thank you for using the system" << endl;
                    return;
                default:
                    cout << endl << "❌ Invalid choice" << endl;
            }
        }
    }
};

int main() {
    // Set Arabic support for console
    system("chcp 65001");
    
    SimpleEmergencySystem system;
    system.run();
    
    return 0;
}
