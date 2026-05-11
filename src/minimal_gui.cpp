#include "Patient.h"
#include "HardwareDevice.h"
#include "AISymptomAnalyzer.h"
#include "DatabaseManager.h"
#include "EmergencySorter.h"
#include <QApplication>
#include <QMainWindow>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QDateTime>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

class MinimalEmergencyGUI : public QMainWindow {
private:
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QTextEdit* displayArea;
    QLabel* statusLabel;
    
    // Main buttons
    QPushButton* registerPatientBtn;
    QPushButton* vitalSignsBtn;
    QPushButton* aiAnalysisBtn;
    QPushButton* patientQueueBtn;
    QPushButton* searchPatientBtn;
    QPushButton* updatePatientBtn;
    QPushButton* triageOpsBtn;
    QPushButton* statisticsBtn;
    QPushButton* databaseOpsBtn;
    QPushButton* emergencyOpsBtn;
    QPushButton* exitBtn;
    
    // System components
    DatabaseManager* databaseManager;
    AISymptomAnalyzer* aiAnalyzer;
    EmergencySorter* emergencySorter;
    HardwareDevice* hardwareDevice;

public:
    MinimalEmergencyGUI(QWidget* parent = nullptr);
    ~MinimalEmergencyGUI();

private:
    void setupUI();
    void updateDisplay(const QString& message);
    QString getPatientDisplayText(const Patient& patient);
    
public slots:
    void registerNewPatient();
    void measureVitalSigns();
    void performAIAnalysis();
    void viewPatientQueue();
    void searchPatient();
    void updatePatientInfo();
    void triageOperations();
    void statisticsAndReports();
    void databaseOperations();
    void emergencyOperations();
    void exitApplication();
};

MinimalEmergencyGUI::MinimalEmergencyGUI(QWidget* parent) 
    : QMainWindow(parent) {
    
    setWindowTitle("Emergency Management System");
    setMinimumSize(800, 600);
    resize(1000, 700);
    
    // Initialize system components
    databaseManager = new DatabaseManager();
    aiAnalyzer = new AISymptomAnalyzer();
    emergencySorter = new EmergencySorter(databaseManager, aiAnalyzer);
    hardwareDevice = new HardwareDevice();
    
    setupUI();
    
    updateDisplay("Emergency Management System initialized successfully!");
}

MinimalEmergencyGUI::~MinimalEmergencyGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void MinimalEmergencyGUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Status display
    displayArea = new QTextEdit();
    displayArea->setReadOnly(true);
    displayArea->setMaximumHeight(200);
    mainLayout->addWidget(displayArea);
    
    // Status label
    statusLabel = new QLabel("System Ready");
    statusLabel->setStyleSheet("QLabel { color: green; font-weight: bold; }");
    mainLayout->addWidget(statusLabel);
    
    // Button layout
    QVBoxLayout* buttonLayout = new QVBoxLayout();
    
    registerPatientBtn = new QPushButton("Register New Patient");
    vitalSignsBtn = new QPushButton("Measure Vital Signs");
    aiAnalysisBtn = new QPushButton("AI Symptom Analysis");
    patientQueueBtn = new QPushButton("View Patient Queue");
    searchPatientBtn = new QPushButton("Search Patient");
    updatePatientBtn = new QPushButton("Update Patient Info");
    triageOpsBtn = new QPushButton("Triage Operations");
    statisticsBtn = new QPushButton("Statistics & Reports");
    databaseOpsBtn = new QPushButton("Database Operations");
    emergencyOpsBtn = new QPushButton("Emergency Operations");
    exitBtn = new QPushButton("Exit");
    
    buttonLayout->addWidget(registerPatientBtn);
    buttonLayout->addWidget(vitalSignsBtn);
    buttonLayout->addWidget(aiAnalysisBtn);
    buttonLayout->addWidget(patientQueueBtn);
    buttonLayout->addWidget(searchPatientBtn);
    buttonLayout->addWidget(updatePatientBtn);
    buttonLayout->addWidget(triageOpsBtn);
    buttonLayout->addWidget(statisticsBtn);
    buttonLayout->addWidget(databaseOpsBtn);
    buttonLayout->addWidget(emergencyOpsBtn);
    buttonLayout->addWidget(exitBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    // Connect signals without Q_OBJECT/slots - using direct function pointers
    registerPatientBtn->connect(registerPatientBtn, &QPushButton::clicked, [this]() { registerNewPatient(); });
    vitalSignsBtn->connect(vitalSignsBtn, &QPushButton::clicked, [this]() { measureVitalSigns(); });
    aiAnalysisBtn->connect(aiAnalysisBtn, &QPushButton::clicked, [this]() { performAIAnalysis(); });
    patientQueueBtn->connect(patientQueueBtn, &QPushButton::clicked, [this]() { viewPatientQueue(); });
    searchPatientBtn->connect(searchPatientBtn, &QPushButton::clicked, [this]() { searchPatient(); });
    updatePatientBtn->connect(updatePatientBtn, &QPushButton::clicked, [this]() { updatePatientInfo(); });
    triageOpsBtn->connect(triageOpsBtn, &QPushButton::clicked, [this]() { triageOperations(); });
    statisticsBtn->connect(statisticsBtn, &QPushButton::clicked, [this]() { statisticsAndReports(); });
    databaseOpsBtn->connect(databaseOpsBtn, &QPushButton::clicked, [this]() { databaseOperations(); });
    emergencyOpsBtn->connect(emergencyOpsBtn, &QPushButton::clicked, [this]() { emergencyOperations(); });
    exitBtn->connect(exitBtn, &QPushButton::clicked, [this]() { exitApplication(); });
}

void MinimalEmergencyGUI::registerNewPatient() {
    updateDisplay("Registering new patient...");
    updateDisplay("Patient registration functionality would be implemented here.");
}

void MinimalEmergencyGUI::measureVitalSigns() {
    updateDisplay("Measuring vital signs...");
    updateDisplay("Vital signs measurement functionality would be implemented here.");
}

void MinimalEmergencyGUI::performAIAnalysis() {
    updateDisplay("Performing AI analysis...");
    updateDisplay("AI symptom analysis functionality would be implemented here.");
}

void MinimalEmergencyGUI::viewPatientQueue() {
    updateDisplay("Loading patient queue...");
    try {
        vector<Patient> patients = databaseManager->loadAllPatients();
        if (patients.empty()) {
            updateDisplay("No patients in the database.");
        } else {
            QString displayText = QString("Patient Queue (%1 patients):\n\n").arg(patients.size());
            for (size_t i = 0; i < patients.size() && i < 10; ++i) {
                displayText += QString("%1. ID: %2, Name: %3, Priority: %4\n")
                    .arg(i + 1)
                    .arg(patients[i].getPatientId())
                    .arg(QString::fromStdString(patients[i].getName()))
                    .arg(patients[i].getPriorityScore());
            }
            updateDisplay(displayText);
        }
    } catch (const exception& e) {
        updateDisplay(QString("Error loading patient queue: %1").arg(e.what()));
    }
}

void MinimalEmergencyGUI::searchPatient() {
    updateDisplay("Search functionality would be implemented here.");
}

void MinimalEmergencyGUI::updatePatientInfo() {
    updateDisplay("Update patient functionality would be implemented here.");
}

void MinimalEmergencyGUI::triageOperations() {
    updateDisplay("Triage operations functionality would be implemented here.");
}

void MinimalEmergencyGUI::statisticsAndReports() {
    updateDisplay("Statistics and reports functionality would be implemented here.");
}

void MinimalEmergencyGUI::databaseOperations() {
    updateDisplay("Database operations functionality would be implemented here.");
}

void MinimalEmergencyGUI::emergencyOperations() {
    updateDisplay("Emergency operations functionality would be implemented here.");
}

void MinimalEmergencyGUI::exitApplication() {
    close();
}

void MinimalEmergencyGUI::updateDisplay(const QString& message) {
    displayArea->append(QString("[%1] %2")
        .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
        .arg(message));
    statusLabel->setText("Last Action: " + QDateTime::currentDateTime().toString("hh:mm:ss"));
}

QString MinimalEmergencyGUI::getPatientDisplayText(const Patient& patient) {
    return QString("ID: %1, Name: %2, Age: %3, Gender: %4, Priority: %5, Triage: %6")
        .arg(patient.getPatientId())
        .arg(QString::fromStdString(patient.getName()))
        .arg(patient.getAge())
        .arg(QString::fromStdString(patient.getGender()))
        .arg(patient.getPriorityScore())
        .arg(QString::fromStdString(patient.getTriageLevelString()));
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    try {
        MinimalEmergencyGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "System Error", 
            QString("Fatal error occurred: %1").arg(e.what()));
        return 1;
    }
}
