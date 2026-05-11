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

class ValidatedPatientDialog : public QDialog {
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
    QLabel* validationLabel;
    
public:
    ValidatedPatientDialog(QWidget* parent = nullptr);
    ~ValidatedPatientDialog();
    
    Patient getPatientData() const;
    QString getSymptoms() const;
    QString getDoctorName() const;
    bool isHardwareMode() const;
    VitalSigns getVitalSigns() const;
    bool validateInput() const;
    
private:
    void setupValidators();
    bool validateTemperature(double temp) const;
    bool validateBloodPressure(int systolic, int diastolic) const;
    bool validateOxygenLevel(int oxygen) const;
    bool validateAge(int age) const;
    bool validateSymptoms(const QString& symptoms) const;
    bool validateName(const QString& name) const;
    void showValidationError(const QString& field, const QString& message) const;
};

ValidatedPatientDialog::ValidatedPatientDialog(QWidget* parent) 
    : QDialog(parent) {
    setWindowTitle("تسجيل مريض جديد - Patient Registration");
    setModal(true);
    resize(550, 500);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Validation status label
    validationLabel = new QLabel("📋 Please enter valid medical data - الرجاء إدخال بيانات طبية صحيحة");
    validationLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; padding: 10px; background: #FFF3CD; border-radius: 5px; }");
    validationLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(validationLabel);
    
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
    doctorNameEdit->setPlaceholderText("أدخل اسم الطبيب - Enter doctor name");
    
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
    bpSystolicEdit->setPlaceholderText("120 (Normal: 90-140)");
    
    bpDiastolicEdit = new QLineEdit();
    bpDiastolicEdit->setPlaceholderText("80 (Normal: 60-90)");
    
    oxygenEdit = new QLineEdit();
    oxygenEdit->setPlaceholderText("98 (Normal: 95-100)");
    
    temperatureEdit = new QLineEdit();
    temperatureEdit->setPlaceholderText("36.5 (Normal: 36.0-37.5)");
    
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
    
    // Setup validators
    setupValidators();
    
    // Connect signals
    connect(dataEntryModeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), 
            [this]() { 
                bool hardwareMode = isHardwareMode();
                hardwareGroup->setVisible(hardwareMode);
            });
    
    connect(registerBtn, &QPushButton::clicked, [this]() {
        if (!validateInput()) {
            return;
        }
        accept();
    });
    
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

ValidatedPatientDialog::~ValidatedPatientDialog() {}

void ValidatedPatientDialog::setupValidators() {
    // Temperature validator: 35.0 - 42.0°C (realistic human body temperature range)
    QDoubleValidator* tempValidator = new QDoubleValidator(35.0, 42.0, 1, this);
    tempValidator->setNotation(QDoubleValidator::StandardNotation);
    temperatureEdit->setValidator(tempValidator);
    
    // Blood pressure validators
    QIntValidator* systolicValidator = new QIntValidator(70, 200, this); // Realistic systolic range
    bpSystolicEdit->setValidator(systolicValidator);
    
    QIntValidator* diastolicValidator = new QIntValidator(40, 130, this); // Realistic diastolic range
    bpDiastolicEdit->setValidator(diastolicValidator);
    
    // Oxygen level validator: 70 - 100% (realistic range)
    QIntValidator* oxygenValidator = new QIntValidator(70, 100, this);
    oxygenEdit->setValidator(oxygenValidator);
    
    // Name validator: letters, spaces, hyphens only
    QRegularExpression nameRegex("^[a-zA-Z\u0600-\u06FF\\s\\-]{2,50}$");
    QRegularExpressionValidator* nameValidator = new QRegularExpressionValidator(nameRegex, this);
    nameEdit->setValidator(nameValidator);
    
    // Age is already limited by QSpinBox (0-120)
    
    // Symptoms validator: letters, spaces, commas, basic medical terms
    QRegularExpression symptomsRegex("^[a-zA-Z\u0600-\u06FF\\s\\,\\.\\-]{5,200}$");
    QRegularExpressionValidator* symptomsValidator = new QRegularExpressionValidator(symptomsRegex, this);
    symptomsEdit->setValidator(symptomsValidator);
}

bool ValidatedPatientDialog::validateTemperature(double temp) const {
    if (temp < 35.0 || temp > 42.0) {
        showValidationError("Temperature", "Temperature must be between 35.0°C and 42.0°C\nدرجة الحرارة يجب أن تكون بين 35.0 و 42.0 درجة مئوية");
        return false;
    }
    
    // Additional logical checks
    if (temp < 36.0) {
        showValidationError("Temperature", "Temperature below 36.0°C indicates hypothermia - Please verify\nدرجة الحرارة أقل من 36.0 تدل على انخفاض الحرارة - الرجاء التحقق");
        return false;
    }
    
    if (temp > 40.0) {
        showValidationError("Temperature", "Temperature above 40.0°C indicates high fever - Please verify\nدرجة الحرارة أعلى من 40.0 تدل على حمى شديدة - الرجاء التحقق");
        return false;
    }
    
    return true;
}

bool ValidatedPatientDialog::validateBloodPressure(int systolic, int diastolic) const {
    // Basic range validation
    if (systolic < 70 || systolic > 200) {
        showValidationError("Blood Pressure", "Systolic pressure must be between 70 and 200 mmHg\nضغط الدم الانقباضي يجب أن يكون بين 70 و 200 ملم زئبق");
        return false;
    }
    
    if (diastolic < 40 || diastolic > 130) {
        showValidationError("Blood Pressure", "Diastolic pressure must be between 40 and 130 mmHg\nضغط الدم الانبساطي يجب أن يكون بين 40 و 130 ملم زئبق");
        return false;
    }
    
    // Logical relationship: systolic should be higher than diastolic
    if (systolic <= diastolic) {
        showValidationError("Blood Pressure", "Systolic pressure must be higher than diastolic pressure\nضغط الدم الانقباضي يجب أن يكون أعلى من الانبساطي");
        return false;
    }
    
    // Pulse pressure check (difference between systolic and diastolic)
    int pulsePressure = systolic - diastolic;
    if (pulsePressure < 20 || pulsePressure > 100) {
        showValidationError("Blood Pressure", "Pulse pressure (systolic-diastolic) should be between 20-100 mmHg\nفرق ضغط الدم يجب أن يكون بين 20-100 ملم زئبق");
        return false;
    }
    
    return true;
}

bool ValidatedPatientDialog::validateOxygenLevel(int oxygen) const {
    if (oxygen < 70 || oxygen > 100) {
        showValidationError("Oxygen Level", "Oxygen saturation must be between 70% and 100%\nمستوى الأكسجين يجب أن يكون بين 70% و 100%");
        return false;
    }
    
    if (oxygen < 95) {
        showValidationError("Oxygen Level", "Oxygen saturation below 95% may indicate respiratory issues - Please verify\nمستوى الأكسجين أقل من 95% قد يدل على مشاكل تنفسية - الرجاء التحقق");
        return false;
    }
    
    return true;
}

bool ValidatedPatientDialog::validateAge(int age) const {
    if (age < 0 || age > 120) {
        showValidationError("Age", "Age must be between 0 and 120 years\nالعمر يجب أن يكون بين 0 و 120 سنة");
        return false;
    }
    
    if (age > 100) {
        showValidationError("Age", "Please verify age - Centenarian patients are rare\nالرجاء التحقق من العمر - المرضى فوق 100 سنة نادرون");
        return false;
    }
    
    return true;
}

bool ValidatedPatientDialog::validateName(const QString& name) const {
    if (name.trimmed().isEmpty()) {
        showValidationError("Name", "Patient name cannot be empty\nاسم المريض لا يمكن أن يكون فارغاً");
        return false;
    }
    
    if (name.length() < 2) {
        showValidationError("Name", "Patient name must be at least 2 characters\nاسم المريض يجب أن يكون على الأقل حرفين");
        return false;
    }
    
    if (name.length() > 50) {
        showValidationError("Name", "Patient name must be less than 50 characters\nاسم المريض يجب أن يكون أقل من 50 حرفاً");
        return false;
    }
    
    return true;
}

bool ValidatedPatientDialog::validateSymptoms(const QString& symptoms) const {
    if (symptoms.trimmed().isEmpty()) {
        showValidationError("Symptoms", "Symptoms description cannot be empty\nوصف الأعراض لا يمكن أن يكون فارغاً");
        return false;
    }
    
    if (symptoms.length() < 5) {
        showValidationError("Symptoms", "Symptoms description must be at least 5 characters\nوصف الأعراض يجب أن يكون على الأقل 5 أحرف");
        return false;
    }
    
    if (symptoms.length() > 200) {
        showValidationError("Symptoms", "Symptoms description must be less than 200 characters\nوصف الأعراض يجب أن يكون أقل من 200 حرف");
        return false;
    }
    
    return true;
}

void ValidatedPatientDialog::showValidationError(const QString& field, const QString& message) const {
    validationLabel->setText(QString("❌ %1 Error: %2").arg(field).arg(message));
    validationLabel->setStyleSheet("QLabel { color: #f44336; font-weight: bold; padding: 10px; background: #ffebee; border-radius: 5px; }");
    QMessageBox::warning(const_cast<ValidatedPatientDialog*>(this), 
                        QString("Validation Error - خطأ في التحقق: %1").arg(field), 
                        message);
}

bool ValidatedPatientDialog::validateInput() const {
    // Reset validation label
    validationLabel->setText("📋 Validating input... - جاري التحقق من الإدخال...");
    validationLabel->setStyleSheet("QLabel { color: #2196F3; font-weight: bold; padding: 10px; background: #E3F2FD; border-radius: 5px; }");
    
    // Validate name
    if (!validateName(nameEdit->text())) {
        nameEdit->setFocus();
        return false;
    }
    
    // Validate age
    if (!validateAge(ageSpinBox->value())) {
        ageSpinBox->setFocus();
        return false;
    }
    
    // Validate symptoms
    if (!validateSymptoms(symptomsEdit->text())) {
        symptomsEdit->setFocus();
        return false;
    }
    
    // Validate hardware data if in hardware mode
    if (isHardwareMode()) {
        bool ok;
        
        // Temperature
        double temp = temperatureEdit->text().toDouble(&ok);
        if (!ok || !validateTemperature(temp)) {
            temperatureEdit->setFocus();
            return false;
        }
        
        // Blood pressure
        int systolic = bpSystolicEdit->text().toInt(&ok);
        if (!ok) {
            showValidationError("Blood Pressure", "Invalid systolic pressure value\nقيمة ضغط الدم الانقباضي غير صالحة");
            bpSystolicEdit->setFocus();
            return false;
        }
        
        int diastolic = bpDiastolicEdit->text().toInt(&ok);
        if (!ok || !validateBloodPressure(systolic, diastolic)) {
            if (ok) bpDiastolicEdit->setFocus();
            else bpSystolicEdit->setFocus();
            return false;
        }
        
        // Oxygen level
        int oxygen = oxygenEdit->text().toInt(&ok);
        if (!ok || !validateOxygenLevel(oxygen)) {
            oxygenEdit->setFocus();
            return false;
        }
    }
    
    // All validations passed
    validationLabel->setText("✅ All validations passed - تم التحقق من جميع البيانات بنجاح");
    validationLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; padding: 10px; background: #E8F5E8; border-radius: 5px; }");
    return true;
}

Patient ValidatedPatientDialog::getPatientData() const {
    QString gender = genderCombo->currentText().contains("Male") ? "Male" : "Female";
    return Patient(0, nameEdit->text().toStdString(), ageSpinBox->value(), gender.toStdString());
}

QString ValidatedPatientDialog::getSymptoms() const {
    return symptomsEdit->text();
}

QString ValidatedPatientDialog::getDoctorName() const {
    return doctorNameEdit->text();
}

bool ValidatedPatientDialog::isHardwareMode() const {
    return dataEntryModeCombo->currentText().contains("Hardware");
}

VitalSigns ValidatedPatientDialog::getVitalSigns() const {
    VitalSigns vitals;
    vitals.bloodPressureSystolic = bpSystolicEdit->text().toDouble();
    vitals.bloodPressureDiastolic = bpDiastolicEdit->text().toDouble();
    vitals.oxygenLevel = oxygenEdit->text().toDouble();
    vitals.temperature = temperatureEdit->text().toDouble();
    vitals.timestamp = time(nullptr);
    return vitals;
}

class ValidatedEmergencyGUI : public QMainWindow {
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
    ValidatedEmergencyGUI(QWidget* parent = nullptr);
    ~ValidatedEmergencyGUI();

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

ValidatedEmergencyGUI::ValidatedEmergencyGUI(QWidget* parent) 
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
    connect(hardwareTimer, &QTimer::timeout, this, &ValidatedEmergencyGUI::updateHardwareStatus);
    hardwareTimer->start(2000); // Update every 2 seconds
    
    updateDisplay("🔒 Advanced Emergency Management System with Strict Validation initialized successfully! - تم تهيئة نظام إدارة الطوارئ المتقدم مع التحقق الصارم بنجاح!");
}

ValidatedEmergencyGUI::~ValidatedEmergencyGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void ValidatedEmergencyGUI::setupUI() {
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

void ValidatedEmergencyGUI::setupHeader() {
    // Header with university branding
    QWidget* headerWidget = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    
    // Title
    titleLabel = new QLabel("🔒 نظام إدارة الطوارئ المتقدم\nAdvanced Emergency Management System");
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

void ValidatedEmergencyGUI::setupPatientTable() {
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

void ValidatedEmergencyGUI::setupButtons() {
    registerPatientBtn = new QPushButton("🔒 تسجيل مريض جديد - New Patient");
    vitalSignsBtn = new QPushButton("💓 قياس العلامات الحيوية - Vital Signs");
    aiAnalysisBtn = new QPushButton("🤖 تحليل الأعراض بالذكاء الاصطناعي - AI Analysis");
    patientQueueBtn = new QPushButton("📋 عرض قائمة الانتظار - View Queue");
    searchPatientBtn = new QPushButton("🔍 البحث عن مريض - Search Patient");
    updatePatientBtn = new QPushButton("✏️ تعديل مريض - Edit Patient");
    deletePatientBtn = new QPushButton("🗑️ حذف مريض - Delete Patient");
    sortTableBtn = new QPushButton("📊 ترتيب الجدول - Sort Table");
    aboutBtn = new QPushButton("ℹ️ حول البرنامج - About");
    exitBtn = new QPushButton("🚪 خروج - Exit");
    
    // Set minimum button sizes
    for (QPushButton* btn : {registerPatientBtn, vitalSignsBtn, aiAnalysisBtn, patientQueueBtn, 
                               searchPatientBtn, updatePatientBtn, deletePatientBtn, sortTableBtn, aboutBtn, exitBtn}) {
        btn->setMinimumWidth(120);
        btn->setMinimumHeight(35);
    }
}

void ValidatedEmergencyGUI::applyModernStyling() {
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

void ValidatedEmergencyGUI::connectSignals() {
    connect(registerPatientBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(vitalSignsBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("🔒 جاري قياس العلامات الحيوية... - Measuring vital signs..."); 
    });
    connect(aiAnalysisBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(patientQueueBtn, &QPushButton::clicked, [this]() { updatePatientTable(); });
    connect(searchPatientBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("🔒 وظيفة البحث قيد التطوير... - Search function under development..."); 
    });
    connect(updatePatientBtn, &QPushButton::clicked, [this]() { editSelectedPatient(); });
    connect(deletePatientBtn, &QPushButton::clicked, [this]() { deleteSelectedPatient(); });
    connect(sortTableBtn, &QPushButton::clicked, [this]() { sortPatientTable(); });
    connect(aboutBtn, &QPushButton::clicked, [this]() { showAboutDialog(); });
    connect(exitBtn, &QPushButton::clicked, [this]() { close(); });
}

void ValidatedEmergencyGUI::showPatientDialog() {
    ValidatedPatientDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        QString doctorName = dialog.getDoctorName();
        
        // Save patient to database
        if (databaseManager->savePatient(patient)) {
            addPatientToTable(patient);
            updateDisplay(QString("✅ تم تسجيل المريض: %1 - Patient registered: %1")
                .arg(QString::fromStdString(patient.getName())));
            
            // Perform AI analysis
            if (!symptoms.isEmpty()) {
                analyzePatientCondition(patient, symptoms);
            }
        } else {
            updateDisplay("❌ فشل تسجيل المريض - Failed to register patient");
        }
    }
}

void ValidatedEmergencyGUI::analyzePatientCondition(const Patient& patient, const QString& symptoms) {
    updateDisplay("🔒 جاري تحليل الأعراض باستخدام الذكاء الاصطناعي... - Analyzing symptoms with AI...");
    
    try {
        // AI Triage Logic
        int severityLevel = getSeverityLevel(symptoms);
        
        // Determine triage level
        QString triageLevel = getTriageLevel(patient);
        
        updateDisplay(QString("✅ نتيجة التحليل: %1 - مستوى الخطورة: %2 - التقييم: %3")
            .arg(QString::fromStdString(patient.getName()))
            .arg(severityLevel)
            .arg(triageLevel));
            
    } catch (const exception& e) {
        updateDisplay(QString("❌ خطأ في التحليل: %1 - Analysis Error: %1")
            .arg(e.what()));
    }
}

int ValidatedEmergencyGUI::getSeverityLevel(const QString& severity) const {
    if (severity.contains("Critical") || severity.contains("خطير")) {
        return 3; // High priority
    } else if (severity.contains("Moderate") || severity.contains("متوسط")) {
        return 2; // Medium priority
    } else {
        return 1; // Normal priority
    }
}

QString ValidatedEmergencyGUI::getTriageLevel(const Patient& patient) const {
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

void ValidatedEmergencyGUI::updatePatientTable() {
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
        
        updateDisplay(QString("✅ تم تحميل %1 مريض - Loaded %1 patients").arg(patients.size()));
            
    } catch (const exception& e) {
        updateDisplay(QString("❌ خطأ في تحميل قائمة الانتظار: %1 - Error loading patient queue: %1")
            .arg(e.what()));
    }
}

void ValidatedEmergencyGUI::addPatientToTable(const Patient& patient) {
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

void ValidatedEmergencyGUI::editSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        updateDisplay(QString("✏️ تعديل بيانات المريض: %1 - Editing patient: %1").arg(patientName));
    } else {
        updateDisplay("⚠️ الرجاء اختيار مريض للتعديل - Please select a patient to edit");
    }
}

void ValidatedEmergencyGUI::deleteSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        int reply = QMessageBox::question(this, "تأكيد الحذف - Confirm Delete", 
                                     QString("هل أنت متأكد من حذف المريض: %1؟\nAre you sure you want to delete patient: %1?")
                                     .arg(patientName),
                                     QMessageBox::Yes | QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            patientTable->removeRow(currentRow);
            updateDisplay(QString("🗑️ تم حذف المريض: %1 - Patient deleted: %1").arg(patientName));
        }
    } else {
        updateDisplay("⚠️ الرجاء اختيار مريض للحذف - Please select a patient to delete");
    }
}

void ValidatedEmergencyGUI::sortPatientTable() {
    updateDisplay("🔒 جاري ترتيب الجدول حسب الأولوية... - Sorting table by priority...");
    patientTable->sortItems(5, Qt::DescendingOrder); // Sort by priority column
    updateDisplay("✅ تم ترتيب الجدول بنجاح - Table sorted successfully");
}

void ValidatedEmergencyGUI::showAboutDialog() {
    QString aboutText = QString(
        "🔒 Advanced Emergency Management System\n"
        "نظام إدارة الطوارئ المتقدم\n\n"
        "الجامعة: %1\n"
        "University: %1\n\n"
        "فريق العمل:\n"
        "Development Team:\n"
        "%2\n\n"
        "المشرف: %3\n"
        "Supervisor: %3\n\n"
        "الإصدار: 1.0\n"
        "Version: 1.0\n\n"
        "🔒 Features: Strict medical data validation"
    ).arg(universityName).arg(teamMembers).arg(supervisorName);
    
    QMessageBox::about(this, "حول البرنامج - About", aboutText);
}

void ValidatedEmergencyGUI::updateHardwareStatus() {
    try {
        if (hardwareDevice->isDeviceConnected()) {
            hardwareStatusLabel->setText("🔒 حالة الهاردوير: متصل - Hardware Status: Connected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; }");
        } else {
            hardwareStatusLabel->setText("🔒 حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; }");
        }
    } catch (const exception& e) {
        hardwareStatusLabel->setText("❌ خطأ في فحص الهاردوير - Hardware check error");
        hardwareStatusLabel->setStyleSheet("QLabel { color: #F44336; font-weight: bold; }");
    }
}

void ValidatedEmergencyGUI::updateDisplay(const QString& message) {
    if (statusLabel) {
        statusLabel->setText(message);
        statusLabel->setAlignment(Qt::AlignCenter);
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    try {
        ValidatedEmergencyGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "خطأ في النظام - System Error", 
            QString("حدث خطأ fatal: %1").arg(e.what()));
        return 1;
    }
}
