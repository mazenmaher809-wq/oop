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
#include <QHeaderView>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QRegularExpressionValidator>
#include <QPixmap>
#include <QScrollArea>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

class PatientRegistrationDialog : public QDialog {
private:
    QLineEdit* nameEdit;
    QSpinBox* ageSpinBox;
    QComboBox* genderCombo;
    QLineEdit* symptomsEdit;
    QComboBox* severityCombo;
    QComboBox* dataEntryModeCombo;
    QGroupBox* hardwareGroup;
    QLineEdit* bpSystolicEdit;
    QLineEdit* bpDiastolicEdit;
    QLineEdit* oxygenEdit;
    QLineEdit* temperatureEdit;
    QPushButton* registerBtn;
    QPushButton* cancelBtn;
    QLineEdit* doctorNameEdit;
    
public:
    PatientRegistrationDialog(QWidget* parent = nullptr);
    ~PatientRegistrationDialog();
    
    Patient getPatientData() const;
    QString getSymptoms() const;
    QString getDoctorName() const;
    bool isHardwareMode() const;
    VitalSigns getVitalSigns() const;
    bool validateInput() const;
    
private:
    void onDataEntryModeChanged();
    void onRegisterClicked();
};

PatientRegistrationDialog::PatientRegistrationDialog(QWidget* parent) 
    : QDialog(parent) {
    setWindowTitle("تسجيل مريض جديد - Patient Registration");
    setModal(true);
    resize(500, 450);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Patient Information Group
    QGroupBox* patientGroup = new QGroupBox("معلومات المريض - Patient Information");
    QFormLayout* patientLayout = new QFormLayout(patientGroup);
    
    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("أدخل اسم المريض الكامل - Enter full patient name");
    
    ageSpinBox = new QSpinBox();
    ageSpinBox->setRange(0, 120);
    ageSpinBox->setSuffix(" سنة - years");
    
    genderCombo = new QComboBox();
    genderCombo->addItems({"ذكر - Male", "أنثى - Female"});
    
    symptomsEdit = new QLineEdit();
    symptomsEdit->setPlaceholderText("أدخل الأعراض الرئيسية - Enter main symptoms");
    
    severityCombo = new QComboBox();
    severityCombo->addItems({"عادي - Normal", "متوسط - Moderate", "خطير - Critical"});
    
    dataEntryModeCombo = new QComboBox();
    dataEntryModeCombo->addItems({"إدخال يدوي - Manual Entry", "جهاز الهاردوير - Hardware Device"});
    
    doctorNameEdit = new QLineEdit();
    doctorNameEdit->setPlaceholderText("اسم الطبيب - Doctor Name");
    
    patientLayout->addRow("الاسم الكامل - Full Name:", nameEdit);
    patientLayout->addRow("العمر - Age:", ageSpinBox);
    patientLayout->addRow("الجنس - Gender:", genderCombo);
    patientLayout->addRow("الأعراض - Symptoms:", symptomsEdit);
    patientLayout->addRow("الخطورة - Severity:", severityCombo);
    patientLayout->addRow("طريقة الإدخال - Entry Mode:", dataEntryModeCombo);
    patientLayout->addRow("اسم الطبيب - Doctor:", doctorNameEdit);
    
    // Hardware Data Group
    hardwareGroup = new QGroupBox("بيانات الهاردوير - Hardware Data");
    QFormLayout* hardwareLayout = new QFormLayout(hardwareGroup);
    
    bpSystolicEdit = new QLineEdit();
    bpSystolicEdit->setPlaceholderText("120");
    bpSystolicEdit->setValidator(new QIntValidator(50, 250, this));
    
    bpDiastolicEdit = new QLineEdit();
    bpDiastolicEdit->setPlaceholderText("80");
    bpDiastolicEdit->setValidator(new QIntValidator(30, 150, this));
    
    oxygenEdit = new QLineEdit();
    oxygenEdit->setPlaceholderText("98");
    oxygenEdit->setValidator(new QIntValidator(70, 100, this));
    
    temperatureEdit = new QLineEdit();
    temperatureEdit->setPlaceholderText("36.5");
    temperatureEdit->setValidator(new QDoubleValidator(30.0, 45.0, 1, this));
    
    hardwareLayout->addRow("ضغط الدم الانقباضي - Systolic BP:", bpSystolicEdit);
    hardwareLayout->addRow("ضغط الدم الانبساطي - Diastolic BP:", bpDiastolicEdit);
    hardwareLayout->addRow("مستوى الأكسجين - Oxygen Level:", oxygenEdit);
    hardwareLayout->addRow("درجة الحرارة - Temperature:", temperatureEdit);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    registerBtn = new QPushButton("تسجيل المريض - Register Patient");
    registerBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 8px; font-weight: bold; }");
    
    cancelBtn = new QPushButton("إلغاء - Cancel");
    cancelBtn->setStyleSheet("QPushButton { background-color: #f44336; color: white; padding: 8px; font-weight: bold; }");
    
    buttonLayout->addWidget(registerBtn);
    buttonLayout->addWidget(cancelBtn);
    
    // Main layout
    mainLayout->addWidget(patientGroup);
    mainLayout->addWidget(hardwareGroup);
    mainLayout->addLayout(buttonLayout);
    
    // Initially hide hardware group
    hardwareGroup->setVisible(false);
    
    // Connect signals
    connect(dataEntryModeCombo, SIGNAL(currentIndexChanged(int)), 
            this, SLOT(onDataEntryModeChanged()));
    connect(registerBtn, &QPushButton::clicked, [this]() { onRegisterClicked(); });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

PatientRegistrationDialog::~PatientRegistrationDialog() {}

void PatientRegistrationDialog::onDataEntryModeChanged() {
    bool hardwareMode = isHardwareMode();
    hardwareGroup->setVisible(hardwareMode);
}

void PatientRegistrationDialog::onRegisterClicked() {
    if (!validateInput()) {
        QMessageBox::warning(this, "خطأ في الإدخال - Input Error", 
                         "الرجاء التحقق من جميع البيانات المدخلة - Please verify all entered data");
        return;
    }
    accept();
}

bool PatientRegistrationDialog::validateInput() const {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(const_cast<PatientRegistrationDialog*>(this), "خطأ - Error", "الرجاء إدخال اسم المريض - Please enter patient name");
        nameEdit->setFocus();
        return false;
    }
    
    if (ageSpinBox->value() < 0 || ageSpinBox->value() > 120) {
        QMessageBox::warning(const_cast<PatientRegistrationDialog*>(this), "خطأ - Error", "العمر يجب أن يكون بين 0 و 120 سنة - Age must be between 0 and 120");
        ageSpinBox->setFocus();
        return false;
    }
    
    if (symptomsEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(const_cast<PatientRegistrationDialog*>(this), "خطأ - Error", "الرجاء إدخال الأعراض - Please enter symptoms");
        symptomsEdit->setFocus();
        return false;
    }
    
    return true;
}

Patient PatientRegistrationDialog::getPatientData() const {
    QString gender = genderCombo->currentText().contains("Male") ? "Male" : "Female";
    return Patient(0, nameEdit->text().toStdString(), ageSpinBox->value(), gender.toStdString());
}

QString PatientRegistrationDialog::getSymptoms() const {
    return symptomsEdit->text();
}

QString PatientRegistrationDialog::getDoctorName() const {
    return doctorNameEdit->text();
}

bool PatientRegistrationDialog::isHardwareMode() const {
    return dataEntryModeCombo->currentText().contains("Hardware");
}

VitalSigns PatientRegistrationDialog::getVitalSigns() const {
    VitalSigns vitals;
    vitals.bloodPressureSystolic = bpSystolicEdit->text().toDouble();
    vitals.bloodPressureDiastolic = bpDiastolicEdit->text().toDouble();
    vitals.oxygenLevel = oxygenEdit->text().toDouble();
    vitals.temperature = temperatureEdit->text().toDouble();
    vitals.timestamp = time(nullptr);
    return vitals;
}

class EnhancedWorkingGUI : public QMainWindow {
private:
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QTableWidget* patientTable;
    QLabel* statusLabel;
    QLabel* titleLabel;
    QLabel* teamLabel;
    QLabel* universityLabel;
    
    // Main buttons
    QPushButton* registerPatientBtn;
    QPushButton* vitalSignsBtn;
    QPushButton* aiAnalysisBtn;
    QPushButton* patientQueueBtn;
    QPushButton* searchPatientBtn;
    QPushButton* updatePatientBtn;
    QPushButton* deletePatientBtn;
    QPushButton* sortTableBtn;
    QPushButton* aboutBtn;
    QPushButton* exitBtn;
    
    // System components
    DatabaseManager* databaseManager;
    AISymptomAnalyzer* aiAnalyzer;
    EmergencySorter* emergencySorter;
    HardwareDevice* hardwareDevice;
    
    // Hardware data display
    QLabel* hardwareStatusLabel;
    QTimer* hardwareTimer;
    
    // Team and university info
    QString teamMembers;
    QString universityName;
    QString supervisorName;

public:
    EnhancedWorkingGUI(QWidget* parent = nullptr);
    ~EnhancedWorkingGUI();

private:
    void setupUI();
    void connectSignals();
    void updateDisplay(const QString& message);
    void updatePatientTable();
    void showPatientDialog();
    void analyzePatientCondition(const Patient& patient, const QString& symptoms);
    void addPatientToTable(const Patient& patient);
    void updateHardwareStatus();
    void sortPatientTable();
    void deleteSelectedPatient();
    void editSelectedPatient();
    void showAboutDialog();
    void applyModernStyling();
    void setupHeader();
    void setupPatientTable();
    void setupButtons();
    int getSeverityLevel(const QString& severity) const;
    QString getTriageLevel(const Patient& patient) const;
};

EnhancedWorkingGUI::EnhancedWorkingGUI(QWidget* parent) 
    : QMainWindow(parent) {
    
    setWindowTitle("نظام إدارة الطوارئ المتقدم - Advanced Emergency Management System");
    setMinimumSize(1000, 700);
    resize(1200, 800);
    
    // Initialize team and university info
    teamMembers = "Fady Ahmed - Mazen Mohammed Maher - Ibrahim Hisham Ahmed - Hana Abdallah Abdelrazeq";
    universityName = "Innovation University";
    supervisorName = "Ahmed Salama";
    
    // Initialize system components
    databaseManager = new DatabaseManager();
    aiAnalyzer = new AISymptomAnalyzer();
    emergencySorter = new EmergencySorter(databaseManager, aiAnalyzer);
    hardwareDevice = new HardwareDevice();
    
    setupUI();
    connectSignals();
    applyModernStyling();
    
    // Hardware status timer
    hardwareTimer = new QTimer(this);
    connect(hardwareTimer, &QTimer::timeout, this, &EnhancedWorkingGUI::updateHardwareStatus);
    hardwareTimer->start(2000); // Update every 2 seconds
    
    updateDisplay("تم تهيئة نظام إدارة الطوارئ المتقدم بنجاح! - Advanced Emergency Management System initialized successfully!");
}

EnhancedWorkingGUI::~EnhancedWorkingGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void EnhancedWorkingGUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    setupHeader();
    
    setupPatientTable();
    setupButtons();
    
    // Add all components to main layout
    mainLayout->addWidget(patientTable);
    
    QHBoxLayout* buttonContainer = new QHBoxLayout();
    buttonContainer->addWidget(registerPatientBtn);
    buttonContainer->addWidget(vitalSignsBtn);
    buttonContainer->addWidget(aiAnalysisBtn);
    buttonContainer->addWidget(patientQueueBtn);
    buttonContainer->addWidget(searchPatientBtn);
    buttonContainer->addWidget(updatePatientBtn);
    buttonContainer->addWidget(deletePatientBtn);
    buttonContainer->addWidget(sortTableBtn);
    buttonContainer->addWidget(aboutBtn);
    buttonContainer->addWidget(exitBtn);
    
    mainLayout->addLayout(buttonContainer);
    
    // Status bar
    hardwareStatusLabel = new QLabel("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
    hardwareStatusLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; }");
    mainLayout->addWidget(hardwareStatusLabel);
}

void EnhancedWorkingGUI::setupHeader() {
    // Header with university branding
    QWidget* headerWidget = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    
    // Title
    titleLabel = new QLabel("نظام إدارة الطوارئ المتقدم\nAdvanced Emergency Management System");
    titleLabel->setStyleSheet("QLabel { font-size: 20px; font-weight: bold; color: #2196F3; text-align: center; }");
    titleLabel->setAlignment(Qt::AlignCenter);
    
    // University name
    universityLabel = new QLabel(universityName);
    universityLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #FF9800; text-align: center; }");
    universityLabel->setAlignment(Qt::AlignCenter);
    
    // Team info
    teamLabel = new QLabel("فريق العمل: " + teamMembers + "\nالمشرف: " + supervisorName);
    teamLabel->setStyleSheet("QLabel { font-size: 12px; color: #666; text-align: center; }");
    teamLabel->setAlignment(Qt::AlignCenter);
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(universityLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(teamLabel);
    
    mainLayout->addWidget(headerWidget);
}

void EnhancedWorkingGUI::setupPatientTable() {
    patientTable = new QTableWidget();
    patientTable->setColumnCount(7);
    patientTable->setHorizontalHeaderLabels({
        "ID", 
        "الاسم الكامل - Full Name", 
        "العمر - Age", 
        "الجنس - Gender", 
        "الأعراض - Symptoms",
        "الأولوية - Priority", 
        "التقييم - Triage"
    });
    
    // Table styling
    patientTable->setAlternatingRowColors(true);
    patientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    patientTable->setSelectionMode(QAbstractItemView::SingleSelection);
    patientTable->setSortingEnabled(true);
    patientTable->setMinimumHeight(300);
    
    // Header styling
    QHeaderView* header = patientTable->horizontalHeader();
    header->setStyleSheet("QHeaderView::section { background-color: #2196F3; color: white; padding: 8px; font-weight: bold; }");
    
    // Set column widths
    patientTable->setColumnWidth(0, 50);   // ID
    patientTable->setColumnWidth(1, 200);  // Name
    patientTable->setColumnWidth(2, 80);   // Age
    patientTable->setColumnWidth(3, 100);  // Gender
    patientTable->setColumnWidth(4, 250);  // Symptoms
    patientTable->setColumnWidth(5, 100);  // Priority
    patientTable->setColumnWidth(6, 120);  // Triage
}

void EnhancedWorkingGUI::setupButtons() {
    registerPatientBtn = new QPushButton("تسجيل مريض جديد - New Patient");
    vitalSignsBtn = new QPushButton("قياس العلامات الحيوية - Vital Signs");
    aiAnalysisBtn = new QPushButton("تحليل الأعراض بالذكاء الاصطناعي - AI Analysis");
    patientQueueBtn = new QPushButton("عرض قائمة الانتظار - View Queue");
    searchPatientBtn = new QPushButton("البحث عن مريض - Search Patient");
    updatePatientBtn = new QPushButton("تعديل مريض - Edit Patient");
    deletePatientBtn = new QPushButton("حذف مريض - Delete Patient");
    sortTableBtn = new QPushButton("ترتيب الجدول - Sort Table");
    aboutBtn = new QPushButton("حول البرنامج - About");
    exitBtn = new QPushButton("خروج - Exit");
    
    // Set minimum button sizes
    for (QPushButton* btn : {registerPatientBtn, vitalSignsBtn, aiAnalysisBtn, patientQueueBtn, 
                               searchPatientBtn, updatePatientBtn, deletePatientBtn, sortTableBtn, aboutBtn, exitBtn}) {
        btn->setMinimumWidth(120);
        btn->setMinimumHeight(35);
    }
}

void EnhancedWorkingGUI::applyModernStyling() {
    // Modern button styling
    QString buttonStyle = "QPushButton { "
                        "background-color: #2196F3; "
                        "color: white; "
                        "border: none; "
                        "padding: 8px; "
                        "font-size: 11px; "
                        "font-weight: bold; "
                        "border-radius: 5px; "
                        "} "
                        "QPushButton:hover { "
                        "background-color: #1976D2; "
                        "}";
    
    registerPatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#4CAF50"));
    vitalSignsBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#FF9800"));
    aiAnalysisBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#9C27B0"));
    patientQueueBtn->setStyleSheet(buttonStyle);
    searchPatientBtn->setStyleSheet(buttonStyle);
    updatePatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#FFC107"));
    deletePatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#F44336"));
    sortTableBtn->setStyleSheet(buttonStyle);
    aboutBtn->setStyleSheet(buttonStyle);
    exitBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#607D8B"));
    
    // Table styling
    patientTable->setStyleSheet("QTableWidget { "
                             "gridline-color: #ddd; "
                             "background-color: white; "
                             "alternate-background-color: #f9f9f9; "
                             "selection-background-color: #2196F3; "
                             "selection-color: white; "
                             "}");
}

void EnhancedWorkingGUI::connectSignals() {
    connect(registerPatientBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(vitalSignsBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("جاري قياس العلامات الحيوية... - Measuring vital signs..."); 
    });
    connect(aiAnalysisBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(patientQueueBtn, &QPushButton::clicked, [this]() { updatePatientTable(); });
    connect(searchPatientBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("وظيفة البحث قيد التطوير... - Search function under development..."); 
    });
    connect(updatePatientBtn, &QPushButton::clicked, [this]() { editSelectedPatient(); });
    connect(deletePatientBtn, &QPushButton::clicked, [this]() { deleteSelectedPatient(); });
    connect(sortTableBtn, &QPushButton::clicked, [this]() { sortPatientTable(); });
    connect(aboutBtn, &QPushButton::clicked, [this]() { showAboutDialog(); });
    connect(exitBtn, &QPushButton::clicked, [this]() { close(); });
}

void EnhancedWorkingGUI::showPatientDialog() {
    PatientRegistrationDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        QString doctorName = dialog.getDoctorName();
        
        // Save patient to database
        if (databaseManager->savePatient(patient)) {
            addPatientToTable(patient);
            updateDisplay(QString("تم تسجيل المريض: %1 - Patient registered: %1")
                .arg(QString::fromStdString(patient.getName())));
            
            // Perform AI analysis
            if (!symptoms.isEmpty()) {
                analyzePatientCondition(patient, symptoms);
            }
        } else {
            updateDisplay("فشل تسجيل المريض - Failed to register patient");
        }
    }
}

void EnhancedWorkingGUI::analyzePatientCondition(const Patient& patient, const QString& symptoms) {
    updateDisplay("جاري تحليل الأعراض باستخدام الذكاء الاصطناعي... - Analyzing symptoms with AI...");
    
    try {
        // AI Triage Logic
        int severityLevel = getSeverityLevel(symptoms);
        
        // Update patient priority based on AI analysis
        Patient updatedPatient = patient;
        // Note: You would need to implement setPriorityScore in Patient class
        
        // Determine triage level
        QString triageLevel = getTriageLevel(updatedPatient);
        
        updateDisplay(QString("نتيجة التحليل: %1 - مستوى الخطورة: %2 - التقييم: %3")
            .arg(QString::fromStdString(patient.getName()))
            .arg(severityLevel)
            .arg(triageLevel));
            
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في التحليل: %1 - Analysis Error: %1")
            .arg(e.what()));
    }
}

int EnhancedWorkingGUI::getSeverityLevel(const QString& severity) const {
    if (severity.contains("Critical") || severity.contains("خطير")) {
        return 3; // High priority
    } else if (severity.contains("Moderate") || severity.contains("متوسط")) {
        return 2; // Medium priority
    } else {
        return 1; // Normal priority
    }
}

QString EnhancedWorkingGUI::getTriageLevel(const Patient& patient) const {
    int priority = patient.getPriorityScore();
    
    if (priority >= 30) {
        return "حرج - Critical";
    } else if (priority >= 20) {
        return "عاجل - Urgent";
    } else if (priority >= 10) {
        return "متوسط - Moderate";
    } else {
        return "عادي - Normal";
    }
}

void EnhancedWorkingGUI::updatePatientTable() {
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
            patientTable->setItem(row, 4, new QTableWidgetItem("Symptoms")); // Would be stored in database
            patientTable->setItem(row, 5, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
            patientTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
        }
        
        updateDisplay(QString("تم تحميل %1 مريض - Loaded %1 patients").arg(patients.size()));
            
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في تحميل قائمة الانتظار: %1 - Error loading patient queue: %1")
            .arg(e.what()));
    }
}

void EnhancedWorkingGUI::addPatientToTable(const Patient& patient) {
    int row = patientTable->rowCount();
    patientTable->insertRow(row);
    
    patientTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
    patientTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
    patientTable->setItem(row, 2, new QTableWidgetItem(QString::number(patient.getAge())));
    patientTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patient.getGender())));
    patientTable->setItem(row, 4, new QTableWidgetItem("Symptoms")); // Would be stored in database
    patientTable->setItem(row, 5, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
    patientTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
}

void EnhancedWorkingGUI::editSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        updateDisplay(QString("تعديل بيانات المريض: %1 - Editing patient: %1").arg(patientName));
    } else {
        updateDisplay("الرجاء اختيار مريض للتعديل - Please select a patient to edit");
    }
}

void EnhancedWorkingGUI::deleteSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        int reply = QMessageBox::question(this, "تأكيد الحذف - Confirm Delete", 
                                     QString("هل أنت متأكد من حذف المريض: %1؟\nAre you sure you want to delete patient: %1?")
                                     .arg(patientName),
                                     QMessageBox::Yes | QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            patientTable->removeRow(currentRow);
            updateDisplay(QString("تم حذف المريض: %1 - Patient deleted: %1").arg(patientName));
        }
    } else {
        updateDisplay("الرجاء اختيار مريض للحذف - Please select a patient to delete");
    }
}

void EnhancedWorkingGUI::sortPatientTable() {
    updateDisplay("جاري ترتيب الجدول حسب الأولوية... - Sorting table by priority...");
    patientTable->sortItems(5, Qt::DescendingOrder); // Sort by priority column
    updateDisplay("تم ترتيب الجدول بنجاح - Table sorted successfully");
}

void EnhancedWorkingGUI::showAboutDialog() {
    QString aboutText = QString(
        "نظام إدارة الطوارئ المتقدم\n"
        "Advanced Emergency Management System\n\n"
        "الجامعة: %1\n"
        "University: %1\n\n"
        "فريق العمل:\n"
        "Development Team:\n"
        "%2\n\n"
        "المشرف: %3\n"
        "Supervisor: %3\n\n"
        "الإصدار: 1.0\n"
        "Version: 1.0"
    ).arg(universityName).arg(teamMembers).arg(supervisorName);
    
    QMessageBox::about(this, "حول البرنامج - About", aboutText);
}

void EnhancedWorkingGUI::updateHardwareStatus() {
    try {
        if (hardwareDevice->isDeviceConnected()) {
            hardwareStatusLabel->setText("حالة الهاردوير: متصل - Hardware Status: Connected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; }");
        } else {
            hardwareStatusLabel->setText("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; }");
        }
    } catch (const exception& e) {
        hardwareStatusLabel->setText("خطأ في فحص الهاردوير - Hardware check error");
        hardwareStatusLabel->setStyleSheet("QLabel { color: #F44336; font-weight: bold; }");
    }
}

void EnhancedWorkingGUI::updateDisplay(const QString& message) {
    if (statusLabel) {
        statusLabel->setText(message);
        statusLabel->setAlignment(Qt::AlignCenter);
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    try {
        EnhancedWorkingGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "خطأ في النظام - System Error", 
            QString("حدث خطأ fatal: %1").arg(e.what()));
        return 1;
    }
}
