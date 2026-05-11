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
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QGroupBox>
#include <QFormLayout>
#include <QTableWidget>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDateTime>
#include <QTimer>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

class PatientRegistrationDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* nameEdit;
    QSpinBox* ageSpinBox;
    QComboBox* genderCombo;
    QLineEdit* symptomsEdit;
    QPushButton* hardwareBtn;
    QPushButton* analyzeBtn;
    
public:
    PatientRegistrationDialog(QWidget* parent = nullptr);
    ~PatientRegistrationDialog();
    
    Patient getPatientData() const;
    QString getSymptoms() const;
    
signals:
    void hardwareDataRequested();
    void analysisRequested();
};

PatientRegistrationDialog::PatientRegistrationDialog(QWidget* parent) 
    : QDialog(parent) {
    setWindowTitle("تسجيل مريض جديد - Patient Registration");
    setModal(true);
    resize(400, 300);
    
    QVBoxLayout* layout = new QVBoxLayout(this);
    
    // Patient Information Group
    QGroupBox* patientGroup = new QGroupBox("معلومات المريض - Patient Information");
    QFormLayout* patientLayout = new QFormLayout(patientGroup);
    
    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("أدخل اسم المريض - Enter patient name");
    
    ageSpinBox = new QSpinBox();
    ageSpinBox->setRange(0, 120);
    ageSpinBox->setSuffix(" سنة - years");
    
    genderCombo = new QComboBox();
    genderCombo->addItems({"ذكر - Male", "أنثى - Female"});
    
    symptomsEdit = new QLineEdit();
    symptomsEdit->setPlaceholderText("أدخل الأعراض - Enter symptoms");
    
    patientLayout->addRow("الاسم - Name:", nameEdit);
    patientLayout->addRow("العمر - Age:", ageSpinBox);
    patientLayout->addRow("الجنس - Gender:", genderCombo);
    patientLayout->addRow("الأعراض - Symptoms:", symptomsEdit);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    hardwareBtn = new QPushButton("بيانات الهاردوير - Hardware Data");
    analyzeBtn = new QPushButton("تحليل AI - AI Analysis");
    
    buttonLayout->addWidget(hardwareBtn);
    buttonLayout->addWidget(analyzeBtn);
    
    // Main layout
    layout->addWidget(patientGroup);
    layout->addLayout(buttonLayout);
    
    connect(hardwareBtn, &QPushButton::clicked, this, &PatientRegistrationDialog::hardwareDataRequested);
    connect(analyzeBtn, &QPushButton::clicked, this, &PatientRegistrationDialog::analysisRequested);
}

PatientRegistrationDialog::~PatientRegistrationDialog() {}

Patient PatientRegistrationDialog::getPatientData() const {
    QString gender = genderCombo->currentText().contains("Male") ? "Male" : "Female";
    return Patient(0, nameEdit->text().toStdString(), ageSpinBox->value(), gender.toStdString());
}

QString PatientRegistrationDialog::getSymptoms() const {
    return symptomsEdit->text();
}

class EnhancedEmergencyGUI : public QMainWindow {
    Q_OBJECT

private:
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QTableWidget* patientTable;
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
    
    // Hardware data display
    QLabel* hardwareStatusLabel;
    QTimer* hardwareTimer;

public:
    EnhancedEmergencyGUI(QWidget* parent = nullptr);
    ~EnhancedEmergencyGUI();

private slots:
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
    void updateHardwareStatus();

private:
    void setupUI();
    void connectSignals();
    void updateDisplay(const QString& message);
    void updatePatientTable();
    void showPatientDialog();
    void analyzePatientCondition(const QString& symptoms);
    QString getPatientDisplayText(const Patient& patient);
    void addPatientToTable(const Patient& patient);
};

EnhancedEmergencyGUI::EnhancedEmergencyGUI(QWidget* parent) 
    : QMainWindow(parent) {
    
    setWindowTitle("نظام إدارة الطوارئ - Emergency Management System");
    setMinimumSize(1000, 700);
    resize(1200, 800);
    
    // Initialize system components
    databaseManager = new DatabaseManager();
    aiAnalyzer = new AISymptomAnalyzer();
    emergencySorter = new EmergencySorter(databaseManager, aiAnalyzer);
    hardwareDevice = new HardwareDevice();
    
    setupUI();
    connectSignals();
    
    // Hardware status timer
    hardwareTimer = new QTimer(this);
    connect(hardwareTimer, &QTimer::timeout, this, &EnhancedEmergencyGUI::updateHardwareStatus);
    hardwareTimer->start(2000); // Update every 2 seconds
    
    updateDisplay("تم تهيئة نظام إدارة الطوارئ بنجاح! - Emergency Management System initialized successfully!");
}

EnhancedEmergencyGUI::~EnhancedEmergencyGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void EnhancedEmergencyGUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Status label
    statusLabel = new QLabel("النظام جاهز - System Ready");
    statusLabel->setStyleSheet("QLabel { color: green; font-weight: bold; font-size: 14px; }");
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);
    
    // Hardware status
    hardwareStatusLabel = new QLabel("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
    hardwareStatusLabel->setStyleSheet("QLabel { color: orange; font-weight: bold; }");
    mainLayout->addWidget(hardwareStatusLabel);
    
    // Patient table
    patientTable = new QTableWidget();
    patientTable->setColumnCount(6);
    patientTable->setHorizontalHeaderLabels({"ID", "الاسم - Name", "العمر - Age", "الجنس - Gender", "الأولوية - Priority", "التقييم - Triage"});
    patientTable->setAlternatingRowColors(true);
    patientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mainLayout->addWidget(patientTable);
    
    // Button layout
    QGridLayout* buttonGrid = new QGridLayout();
    
    registerPatientBtn = new QPushButton("تسجيل مريض جديد - Register New Patient");
    vitalSignsBtn = new QPushButton("قياس العلامات الحيوية - Measure Vital Signs");
    aiAnalysisBtn = new QPushButton("تحليل الأعراض بالذكاء الاصطناعي - AI Symptom Analysis");
    patientQueueBtn = new QPushButton("عرض قائمة الانتظار - View Patient Queue");
    searchPatientBtn = new QPushButton("البحث عن مريض - Search Patient");
    updatePatientBtn = new QPushButton("تحديث معلومات المريض - Update Patient Info");
    triageOpsBtn = new QPushButton("عمليات التصنيف - Triage Operations");
    statisticsBtn = new QPushButton("الإحصائيات والتقارير - Statistics & Reports");
    databaseOpsBtn = new QPushButton("عمليات قاعدة البيانات - Database Operations");
    emergencyOpsBtn = new QPushButton("عمليات الطوارئ - Emergency Operations");
    exitBtn = new QPushButton("خروج - Exit");
    
    // Arrange buttons in grid
    buttonGrid->addWidget(registerPatientBtn, 0, 0);
    buttonGrid->addWidget(vitalSignsBtn, 0, 1);
    buttonGrid->addWidget(aiAnalysisBtn, 0, 2);
    buttonGrid->addWidget(patientQueueBtn, 1, 0);
    buttonGrid->addWidget(searchPatientBtn, 1, 1);
    buttonGrid->addWidget(updatePatientBtn, 1, 2);
    buttonGrid->addWidget(triageOpsBtn, 2, 0);
    buttonGrid->addWidget(statisticsBtn, 2, 1);
    buttonGrid->addWidget(databaseOpsBtn, 2, 2);
    buttonGrid->addWidget(emergencyOpsBtn, 3, 0);
    buttonGrid->addWidget(exitBtn, 3, 1);
    
    mainLayout->addLayout(buttonGrid);
    
    // Set table column widths
    patientTable->setColumnWidth(0, 50);  // ID
    patientTable->setColumnWidth(1, 200); // Name
    patientTable->setColumnWidth(2, 80);  // Age
    patientTable->setColumnWidth(3, 100); // Gender
    patientTable->setColumnWidth(4, 100); // Priority
    patientTable->setColumnWidth(5, 150); // Triage
}

void EnhancedEmergencyGUI::connectSignals() {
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

void EnhancedEmergencyGUI::registerNewPatient() {
    showPatientDialog();
}

void EnhancedEmergencyGUI::showPatientDialog() {
    PatientRegistrationDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        
        // Save patient to database
        if (databaseManager->savePatient(patient)) {
            addPatientToTable(patient);
            updateDisplay(QString("تم تسجيل المريض: %1 - Patient registered: %1")
                .arg(QString::fromStdString(patient.getName())));
            
            // If symptoms provided, perform AI analysis
            if (!symptoms.isEmpty()) {
                analyzePatientCondition(symptoms);
            }
        } else {
            updateDisplay("فشل تسجيل المريض - Failed to register patient");
        }
    }
}

void EnhancedEmergencyGUI::analyzePatientCondition(const QString& symptoms) {
    updateDisplay("جاري تحليل الأعراض باستخدام الذكاء الاصطناعي... - Analyzing symptoms with AI...");
    
    try {
        // Create a temporary patient for analysis
        Patient tempPatient(0, "Temp Patient", 30, "Male");
        
        // Perform AI analysis (this would need to be implemented in AISymptomAnalyzer)
        string symptomsStd = symptoms.toStdString();
        // AI analysis logic would go here
        
        updateDisplay(QString("نتيجة التحليل: تم تحليل %1 - Analysis Result: Analyzed %1")
            .arg(symptoms));
            
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في التحليل: %1 - Analysis Error: %1")
            .arg(e.what()));
    }
}

void EnhancedEmergencyGUI::measureVitalSigns() {
    updateDisplay("جاري قياس العلامات الحيوية من جهاز الهاردوير... - Measuring vital signs from hardware device...");
    
    try {
        // Simulate hardware device reading
        if (hardwareDevice->isDeviceConnected()) {
            auto vitals = hardwareDevice->measureVitalSigns();
            updateDisplay(QString("تم قياس العلامات الحيوية - ضغط الدم: %1/%2, مستوى الأكسجين: %3, درجة الحرارة: %4")
                .arg(vitals.bloodPressureSystolic)
                .arg(vitals.bloodPressureDiastolic)
                .arg(vitals.oxygenLevel)
                .arg(vitals.temperature));
        } else {
            updateDisplay("جهاز الهاردوير غير متصل - Hardware device not connected");
        }
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في قياس العلامات الحيوية: %1 - Vital signs measurement error: %1")
            .arg(e.what()));
    }
}

void EnhancedEmergencyGUI::performAIAnalysis() {
    updateDisplay("فتح نافذة تحليل الأعراض... - Opening symptom analysis window...");
    
    PatientRegistrationDialog dialog(this);
    dialog.setWindowTitle("تحليل الأعراض بالذكاء الاصطناعي - AI Symptom Analysis");
    
    if (dialog.exec() == QDialog::Accepted) {
        QString symptoms = dialog.getSymptoms();
        if (!symptoms.isEmpty()) {
            analyzePatientCondition(symptoms);
        } else {
            updateDisplay("الرجاء إدخال الأعراض للتحليل - Please enter symptoms for analysis");
        }
    }
}

void EnhancedEmergencyGUI::viewPatientQueue() {
    updateDisplay("تحميل قائمة الانتظار... - Loading patient queue...");
    updatePatientTable();
}

void EnhancedEmergencyGUI::updatePatientTable() {
    try {
        vector<Patient> patients = databaseManager->loadAllPatients();
        patientTable->setRowCount(0);
        
        for (const auto& patient : patients) {
            int row = patientTable->rowCount();
            patientTable->insertRow(row);
            
            patientTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
            patientTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
            patientTable->setItem(row, 2, new QTableWidgetItem(QString::number(patient.getAge())));
            patientTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patient.getGender())));
            patientTable->setItem(row, 4, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
            patientTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
        }
        
        updateDisplay(QString("تم تحميل %1 مريض - Loaded %1 patients")
            .arg(patients.size()));
            
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في تحميل قائمة الانتظار: %1 - Error loading patient queue: %1")
            .arg(e.what()));
    }
}

void EnhancedEmergencyGUI::addPatientToTable(const Patient& patient) {
    int row = patientTable->rowCount();
    patientTable->insertRow(row);
    
    patientTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
    patientTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
    patientTable->setItem(row, 2, new QTableWidgetItem(QString::number(patient.getAge())));
    patientTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patient.getGender())));
    patientTable->setItem(row, 4, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
    patientTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
}

void EnhancedEmergencyGUI::searchPatient() {
    updateDisplay("وظيفة البحث عن المرضى قيد التطوير... - Patient search function under development...");
}

void EnhancedEmergencyGUI::updatePatientInfo() {
    updateDisplay("وظيفة تحديث معلومات المرضى قيد التطوير... - Update patient info function under development...");
}

void EnhancedEmergencyGUI::triageOperations() {
    updateDisplay("وظيفة عمليات التصنيف قيد التطوير... - Triage operations function under development...");
}

void EnhancedEmergencyGUI::statisticsAndReports() {
    updateDisplay("وظيفة الإحصائيات والتقارير قيد التطوير... - Statistics and reports function under development...");
}

void EnhancedEmergencyGUI::databaseOperations() {
    updateDisplay("وظيفة عمليات قاعدة البيانات قيد التطوير... - Database operations function under development...");
}

void EnhancedEmergencyGUI::emergencyOperations() {
    updateDisplay("وظيفة عمليات الطوارئ قيد التطوير... - Emergency operations function under development...");
}

void EnhancedEmergencyGUI::exitApplication() {
    close();
}

void EnhancedEmergencyGUI::updateHardwareStatus() {
    try {
        if (hardwareDevice->isDeviceConnected()) {
            hardwareStatusLabel->setText("حالة الهاردوير: متصل - Hardware Status: Connected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: green; font-weight: bold; }");
        } else {
            hardwareStatusLabel->setText("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: orange; font-weight: bold; }");
        }
    } catch (const exception& e) {
        hardwareStatusLabel->setText("خطأ في فحص الهاردوير - Hardware check error");
        hardwareStatusLabel->setStyleSheet("QLabel { color: red; font-weight: bold; }");
    }
}

void EnhancedEmergencyGUI::updateDisplay(const QString& message) {
    statusLabel->setText(message);
    statusLabel->setAlignment(Qt::AlignCenter);
}

QString EnhancedEmergencyGUI::getPatientDisplayText(const Patient& patient) {
    return QString("ID: %1, الاسم: %2, العمر: %3, الجنس: %4, الأولوية: %5, التصنيف: %6")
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
        EnhancedEmergencyGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "خطأ في النظام - System Error", 
            QString("حدث خطأ fatal: %1").arg(e.what()));
        return 1;
    }
}
