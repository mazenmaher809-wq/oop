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
#include <QSplitter>
#include <QTabWidget>
#include <QTextEdit>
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

class ProfessionalPatientDialog : public QDialog {
private:
    QLineEdit* nameEdit;
    QSpinBox* ageSpinBox;
    QComboBox* genderCombo;
    QLineEdit* symptomsEdit;
    QComboBox* severityCombo;
    QComboBox* dataEntryModeCombo;
    QLineEdit* doctorNameEdit;
    QLineEdit* supervisorEdit;
    QGroupBox* hardwareGroup;
    QLineEdit* bpSystolicEdit;
    QLineEdit* bpDiastolicEdit;
    QLineEdit* oxygenEdit;
    QLineEdit* temperatureEdit;
    QPushButton* registerBtn;
    QPushButton* cancelBtn;
    
public:
    ProfessionalPatientDialog(QWidget* parent = nullptr);
    ~ProfessionalPatientDialog();
    
    Patient getPatientData() const;
    QString getSymptoms() const;
    QString getDoctorName() const;
    QString getSupervisorName() const;
    bool isHardwareMode() const;
    VitalSigns getVitalSigns() const;
    bool validateInput() const;
    
private slots:
    void onDataEntryModeChanged();
    void onRegisterClicked();
};

ProfessionalPatientDialog::ProfessionalPatientDialog(QWidget* parent) 
    : QDialog(parent) {
    setWindowTitle("تسجيل مريض جديد - Patient Registration");
    setModal(true);
    resize(600, 500);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Patient Information Group
    QGroupBox* patientGroup = new QGroupBox("معلومات المريض - Patient Information");
    QFormLayout* patientLayout = new QFormLayout(patientGroup);
    
    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("أدخل اسم المريض الكامل - Enter full patient name");
    nameEdit->setStyleSheet("QLineEdit { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    ageSpinBox = new QSpinBox();
    ageSpinBox->setRange(0, 120);
    ageSpinBox->setSuffix(" سنة - years");
    ageSpinBox->setStyleSheet("QSpinBox { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    genderCombo = new QComboBox();
    genderCombo->addItems({"ذكر - Male", "أنثى - Female"});
    genderCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    symptomsEdit = new QLineEdit();
    symptomsEdit->setPlaceholderText("أدخل الأعراض الرئيسية - Enter main symptoms");
    symptomsEdit->setStyleSheet("QLineEdit { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    severityCombo = new QComboBox();
    severityCombo->addItems({"عادي - Normal", "متوسط - Moderate", "خطير - Critical"});
    severityCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    dataEntryModeCombo = new QComboBox();
    dataEntryModeCombo->addItems({"إدخال يدوي - Manual Entry", "جهاز الهاردوير - Hardware Device"});
    dataEntryModeCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    patientLayout->addRow("الاسم الكامل - Full Name:", nameEdit);
    patientLayout->addRow("العمر - Age:", ageSpinBox);
    patientLayout->addRow("الجنس - Gender:", genderCombo);
    patientLayout->addRow("الأعراض - Symptoms:", symptomsEdit);
    patientLayout->addRow("الخطورة - Severity:", severityCombo);
    patientLayout->addRow("طريقة الإدخال - Entry Mode:", dataEntryModeCombo);
    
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
    
    // Medical Staff Information
    QGroupBox* staffGroup = new QGroupBox("معلومات الطاقم الطبي - Medical Staff Information");
    QFormLayout* staffLayout = new QFormLayout(staffGroup);
    
    doctorNameEdit = new QLineEdit();
    doctorNameEdit->setPlaceholderText("أدخل اسم الطبيب - Enter doctor name");
    doctorNameEdit->setStyleSheet("QLineEdit { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    supervisorEdit = new QLineEdit();
    supervisorEdit->setPlaceholderText("أدخل اسم المشرف - Enter supervisor name");
    supervisorEdit->setStyleSheet("QLineEdit { padding: 8px; font-size: 14px; border: 2px solid #ccc; border-radius: 5px; }");
    
    staffLayout->addRow("اسم الطبيب - Doctor Name:", doctorNameEdit);
    staffLayout->addRow("اسم المشرف - Supervisor:", supervisorEdit);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    registerBtn = new QPushButton("تسجيل المريض - Register Patient");
    registerBtn->setStyleSheet("QPushButton { padding: 10px; font-size: 14px; font-weight: bold; background-color: #4CAF50; color: white; border: none; border-radius: 5px; }");
    registerBtn->setMinimumWidth(200);
    
    cancelBtn = new QPushButton("إلغاء - Cancel");
    cancelBtn->setStyleSheet("QPushButton { padding: 10px; font-size: 14px; font-weight: bold; background-color: #f44336; color: white; border: none; border-radius: 5px; }");
    cancelBtn->setMinimumWidth(200);
    
    buttonLayout->addWidget(registerBtn);
    buttonLayout->addWidget(cancelBtn);
    
    // Main layout
    mainLayout->addWidget(patientGroup);
    mainLayout->addWidget(hardwareGroup);
    mainLayout->addWidget(staffGroup);
    mainLayout->addLayout(buttonLayout);
    
    // Initially hide hardware group
    hardwareGroup->setVisible(false);
    
    // Connect signals
    connect(dataEntryModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &ProfessionalPatientDialog::onDataEntryModeChanged);
    connect(registerBtn, &QPushButton::clicked, this, &ProfessionalPatientDialog::onRegisterClicked);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

ProfessionalPatientDialog::~ProfessionalPatientDialog() {}

void ProfessionalPatientDialog::onDataEntryModeChanged() {
    bool hardwareMode = isHardwareMode();
    hardwareGroup->setVisible(hardwareMode);
}

void ProfessionalPatientDialog::onRegisterClicked() {
    if (!validateInput()) {
        QMessageBox::warning(this, "خطأ في الإدخال - Input Error", 
                         "الرجاء التحقق من جميع البيانات المدخلة - Please verify all entered data");
        return;
    }
    accept();
}

bool ProfessionalPatientDialog::validateInput() const {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "خطأ - Error", "الرجاء إدخال اسم المريض - Please enter patient name");
        nameEdit->setFocus();
        return false;
    }
    
    if (ageSpinBox->value() < 0 || ageSpinBox->value() > 120) {
        QMessageBox::warning(this, "خطأ - Error", "العمر يجب أن يكون بين 0 و 120 سنة - Age must be between 0 and 120");
        ageSpinBox->setFocus();
        return false;
    }
    
    if (symptomsEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "خطأ - Error", "الرجاء إدخال الأعراض - Please enter symptoms");
        symptomsEdit->setFocus();
        return false;
    }
    
    if (isHardwareMode()) {
        bool ok = true;
        bpSystolicEdit->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "خطأ - Error", "ضغط الدم غير صالح - Invalid blood pressure");
            bpSystolicEdit->setFocus();
            return false;
        }
        
        bpDiastolicEdit->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "خطأ - Error", "ضغط الدم غير صالح - Invalid blood pressure");
            bpDiastolicEdit->setFocus();
            return false;
        }
    }
    
    return true;
}

Patient ProfessionalPatientDialog::getPatientData() const {
    QString gender = genderCombo->currentText().contains("Male") ? "Male" : "Female";
    return Patient(0, nameEdit->text().toStdString(), ageSpinBox->value(), gender.toStdString());
}

QString ProfessionalPatientDialog::getSymptoms() const {
    return symptomsEdit->text();
}

QString ProfessionalPatientDialog::getDoctorName() const {
    return doctorNameEdit->text();
}

QString ProfessionalPatientDialog::getSupervisorName() const {
    return supervisorEdit->text();
}

bool ProfessionalPatientDialog::isHardwareMode() const {
    return dataEntryModeCombo->currentText().contains("Hardware");
}

VitalSigns ProfessionalPatientDialog::getVitalSigns() const {
    VitalSigns vitals;
    vitals.bloodPressureSystolic = bpSystolicEdit->text().toDouble();
    vitals.bloodPressureDiastolic = bpDiastolicEdit->text().toDouble();
    vitals.oxygenLevel = oxygenEdit->text().toDouble();
    vitals.temperature = temperatureEdit->text().toDouble();
    vitals.timestamp = time(nullptr);
    return vitals;
}

class ProfessionalEmergencyGUI : public QMainWindow {
private:
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QSplitter* mainSplitter;
    QTabWidget* tabWidget;
    QTableWidget* patientTable;
    QLabel* statusLabel;
    QLabel* titleLabel;
    QLabel* logoLabel;
    
    // Main buttons
    QPushButton* registerPatientBtn;
    QPushButton* vitalSignsBtn;
    QPushButton* aiAnalysisBtn;
    QPushButton* searchPatientBtn;
    QPushButton* updatePatientBtn;
    QPushButton* deletePatientBtn;
    QPushButton* sortTableBtn;
    QPushButton* exportBtn;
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

public:
    ProfessionalEmergencyGUI(QWidget* parent = nullptr);
    ~ProfessionalEmergencyGUI();

private:
    void setupUI();
    void connectSignals();
    void updateDisplay(const QString& message);
    void updatePatientTable();
    void showPatientDialog();
    void analyzePatientCondition(const Patient& patient, const QString& symptoms);
    QString getPatientDisplayText(const Patient& patient);
    void addPatientToTable(const Patient& patient);
    void updateHardwareStatus();
    void sortPatientTable();
    void deleteSelectedPatient();
    void editSelectedPatient();
    void exportPatientData();
    void showAboutDialog();
    void applyModernStyling();
    void setupHeader();
    void setupPatientTable();
    void setupButtons();
    void setupStatusBar();
    int getSeverityLevel(const QString& severity) const;
    QString getTriageLevel(const Patient& patient) const;
};

ProfessionalEmergencyGUI::ProfessionalEmergencyGUI(QWidget* parent) 
    : QMainWindow(parent) {
    
    setWindowTitle("نظام إدارة الطوارئ المتقدم - Advanced Emergency Management System");
    setMinimumSize(1200, 800);
    resize(1400, 900);
    
    // Initialize team and university info
    teamMembers = "Fady Ahmed - Mazen Mohammed Maher - Ibrahim Hisham Ahmed - Hana Abdallah Abdelrazeq - Ahmed Salama";
    universityName = "Innovation University";
    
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
    connect(hardwareTimer, &QTimer::timeout, this, &ProfessionalEmergencyGUI::updateHardwareStatus);
    hardwareTimer->start(2000); // Update every 2 seconds
    
    updateDisplay("تم تهيئة نظام إدارة الطوارئ المتقدم بنجاح! - Advanced Emergency Management System initialized successfully!");
}

ProfessionalEmergencyGUI::~ProfessionalEmergencyGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void ProfessionalEmergencyGUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    setupHeader();
    
    // Main splitter for better layout
    mainSplitter = new QSplitter(Qt::Vertical);
    
    // Tab widget for different views
    tabWidget = new QTabWidget();
    tabWidget->setStyleSheet("QTabWidget::pane { border: 1px solid #ccc; background: white; } QTabWidget::tab-bar { alignment: center; }");
    
    // Patient management tab
    QWidget* patientTab = new QWidget();
    QVBoxLayout* patientLayout = new QVBoxLayout(patientTab);
    
    setupPatientTable();
    setupButtons();
    
    patientLayout->addWidget(patientTable);
    patientLayout->addLayout(buttonLayout);
    
    tabWidget->addTab(patientTab, "إدارة المرضى - Patient Management");
    
    mainSplitter->addWidget(tabWidget);
    mainLayout->addWidget(mainSplitter);
    
    setupStatusBar();
}

void ProfessionalEmergencyGUI::setupHeader() {
    // Header with university branding
    QWidget* headerWidget = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    
    // Logo placeholder (you can replace with actual logo)
    logoLabel = new QLabel();
    logoLabel->setPixmap(QPixmap(":/logo.png").scaled(80, 80, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logoLabel->setMinimumSize(80, 80);
    logoLabel->setStyleSheet("QLabel { border: 2px solid #4CAF50; border-radius: 10px; padding: 5px; }");
    
    // Title
    titleLabel = new QLabel("نظام إدارة الطوارئ المتقدم\nAdvanced Emergency Management System");
    titleLabel->setStyleSheet("QLabel { font-size: 24px; font-weight: bold; color: #2196F3; text-align: center; }");
    titleLabel->setAlignment(Qt::AlignCenter);
    
    // University name
    QLabel* universityLabel = new QLabel(universityName);
    universityLabel->setStyleSheet("QLabel { font-size: 18px; font-weight: bold; color: #FF9800; text-align: center; }");
    universityLabel->setAlignment(Qt::AlignCenter);
    
    headerLayout->addWidget(logoLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(universityLabel);
    
    mainLayout->addWidget(headerWidget);
}

void ProfessionalEmergencyGUI::setupPatientTable() {
    patientTable = new QTableWidget();
    patientTable->setColumnCount(8);
    patientTable->setHorizontalHeaderLabels({
        "ID", 
        "الاسم الكامل - Full Name", 
        "العمر - Age", 
        "الجنس - Gender", 
        "الأعراض - Symptoms",
        "الخطورة - Severity",
        "الأولوية - Priority", 
        "التقييم - Triage"
    });
    
    // Table styling
    patientTable->setAlternatingRowColors(true);
    patientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    patientTable->setSelectionMode(QAbstractItemView::SingleSelection);
    patientTable->setSortingEnabled(true);
    patientTable->setMinimumHeight(400);
    
    // Header styling
    QHeaderView* header = patientTable->horizontalHeader();
    header->setStyleSheet("QHeaderView::section { background-color: #2196F3; color: white; padding: 8px; font-weight: bold; }");
    header->setSectionResizeMode(QHeaderView::Interactive);
    
    // Set column widths
    patientTable->setColumnWidth(0, 60);   // ID
    patientTable->setColumnWidth(1, 200);  // Name
    patientTable->setColumnWidth(2, 80);   // Age
    patientTable->setColumnWidth(3, 100);  // Gender
    patientTable->setColumnWidth(4, 250);  // Symptoms
    patientTable->setColumnWidth(5, 100);  // Severity
    patientTable->setColumnWidth(6, 100);  // Priority
    patientTable->setColumnWidth(7, 120);  // Triage
}

void ProfessionalEmergencyGUI::setupButtons() {
    buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);
    
    registerPatientBtn = new QPushButton("تسجيل مريض جديد - New Patient");
    vitalSignsBtn = new QPushButton("قياس العلامات الحيوية - Vital Signs");
    aiAnalysisBtn = new QPushButton("تحليل الأعراض بالذكاء الاصطناعي - AI Analysis");
    searchPatientBtn = new QPushButton("البحث عن مريض - Search Patient");
    updatePatientBtn = new QPushButton("تعديل مريض - Edit Patient");
    deletePatientBtn = new QPushButton("حذف مريض - Delete Patient");
    sortTableBtn = new QPushButton("ترتيب الجدول - Sort Table");
    exportBtn = new QPushButton("تصدير البيانات - Export Data");
    aboutBtn = new QPushButton("حول البرنامج - About");
    exitBtn = new QPushButton("خروج - Exit");
    
    // Set minimum button widths
    for (QPushButton* btn : {registerPatientBtn, vitalSignsBtn, aiAnalysisBtn, searchPatientBtn, 
                               updatePatientBtn, deletePatientBtn, sortTableBtn, exportBtn, aboutBtn, exitBtn}) {
        btn->setMinimumWidth(150);
        btn->setMinimumHeight(40);
    }
}

void ProfessionalEmergencyGUI::setupStatusBar() {
    // Status bar
    QWidget* statusBarWidget = new QWidget();
    QHBoxLayout* statusLayout = new QHBoxLayout(statusBarWidget);
    
    statusLabel = new QLabel("النظام جاهز - System Ready");
    statusLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; font-size: 14px; }");
    
    hardwareStatusLabel = new QLabel("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
    hardwareStatusLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; font-size: 12px; }");
    
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch();
    statusLayout->addWidget(hardwareStatusLabel);
    
    mainLayout->addWidget(statusBarWidget);
}

void ProfessionalEmergencyGUI::applyModernStyling() {
    // Modern button styling
    QString buttonStyle = "QPushButton { "
                        "background-color: #2196F3; "
                        "color: white; "
                        "border: none; "
                        "padding: 10px; "
                        "font-size: 12px; "
                        "font-weight: bold; "
                        "border-radius: 5px; "
                        "} "
                        "QPushButton:hover { "
                        "background-color: #1976D2; "
                        "} "
                        "QPushButton:pressed { "
                        "background-color: #0D47A1; "
                        "}";
    
    registerPatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#4CAF50"));
    vitalSignsBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#FF9800"));
    aiAnalysisBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#9C27B0"));
    searchPatientBtn->setStyleSheet(buttonStyle);
    updatePatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#FFC107"));
    deletePatientBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#F44336"));
    sortTableBtn->setStyleSheet(buttonStyle);
    exportBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#009688"));
    aboutBtn->setStyleSheet(buttonStyle);
    exitBtn->setStyleSheet(buttonStyle.replace("#2196F3", "#607D8B"));
    
    // Table styling
    patientTable->setStyleSheet("QTableWidget { "
                             "gridline-color: #ddd; "
                             "background-color: white; "
                             "alternate-background-color: #f9f9f9; "
                             "selection-background-color: #2196F3; "
                             "selection-color: white; "
                             "} "
                             "QTableWidget::item { "
                             "padding: 8px; "
                             "border: none; "
                             "}");
}

void ProfessionalEmergencyGUI::connectSignals() {
    connect(registerPatientBtn, &QPushButton::clicked, [this]() { registerNewPatient(); });
    connect(vitalSignsBtn, &QPushButton::clicked, [this]() { measureVitalSigns(); });
    connect(aiAnalysisBtn, &QPushButton::clicked, [this]() { performAIAnalysis(); });
    connect(searchPatientBtn, &QPushButton::clicked, [this]() { searchPatient(); });
    connect(updatePatientBtn, &QPushButton::clicked, [this]() { editSelectedPatient(); });
    connect(deletePatientBtn, &QPushButton::clicked, [this]() { deleteSelectedPatient(); });
    connect(sortTableBtn, &QPushButton::clicked, [this]() { sortPatientTable(); });
    connect(exportBtn, &QPushButton::clicked, [this]() { exportPatientData(); });
    connect(aboutBtn, &QPushButton::clicked, [this]() { showAboutDialog(); });
    connect(exitBtn, &QPushButton::clicked, [this]() { exitApplication(); });
}

void ProfessionalEmergencyGUI::registerNewPatient() {
    showPatientDialog();
}

void ProfessionalEmergencyGUI::showPatientDialog() {
    ProfessionalPatientDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        QString doctorName = dialog.getDoctorName();
        QString supervisorName = dialog.getSupervisorName();
        
        // Set patient vital signs if hardware mode
        if (dialog.isHardwareMode()) {
            VitalSigns vitals = dialog.getVitalSigns();
            patient.setVitalSigns(vitals);
        }
        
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

void ProfessionalEmergencyGUI::analyzePatientCondition(const Patient& patient, const QString& symptoms) {
    updateDisplay("جاري تحليل الأعراض باستخدام الذكاء الاصطناعي... - Analyzing symptoms with AI...");
    
    try {
        // AI Triage Logic
        string symptomsStd = symptoms.toStdString();
        
        // Simulate AI analysis based on symptoms and severity
        int severityLevel = getSeverityLevel(symptoms);
        
        // Update patient priority based on AI analysis
        Patient updatedPatient = patient;
        updatedPatient.setPriorityScore(severityLevel * 10);
        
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

int ProfessionalEmergencyGUI::getSeverityLevel(const QString& severity) const {
    if (severity.contains("Critical") || severity.contains("خطير")) {
        return 3; // High priority
    } else if (severity.contains("Moderate") || severity.contains("متوسط")) {
        return 2; // Medium priority
    } else {
        return 1; // Normal priority
    }
}

QString ProfessionalEmergencyGUI::getTriageLevel(const Patient& patient) const {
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

void ProfessionalEmergencyGUI::measureVitalSigns() {
    updateDisplay("جاري قياس العلامات الحيوية من جهاز الهاردوير... - Measuring vital signs from hardware device...");
    
    try {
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

void ProfessionalEmergencyGUI::performAIAnalysis() {
    updateDisplay("فتح نافذة تحليل الأعراض... - Opening symptom analysis window...");
    
    ProfessionalPatientDialog dialog(this);
    dialog.setWindowTitle("تحليل الأعراض بالذكاء الاصطناعي - AI Symptom Analysis");
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        
        if (!symptoms.isEmpty()) {
            analyzePatientCondition(patient, symptoms);
        } else {
            updateDisplay("الرجاء إدخال الأعراض للتحليل - Please enter symptoms for analysis");
        }
    }
}

void ProfessionalEmergencyGUI::searchPatient() {
    updateDisplay("وظيفة البحث عن المرضى قيد التطوير... - Patient search function under development...");
}

void ProfessionalEmergencyGUI::editSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        updateDisplay(QString("تعديل بيانات المريض: %1 - Editing patient: %1").arg(patientName));
    } else {
        updateDisplay("الرجاء اختيار مريض للتعديل - Please select a patient to edit");
    }
}

void ProfessionalEmergencyGUI::deleteSelectedPatient() {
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

void ProfessionalEmergencyGUI::sortPatientTable() {
    updateDisplay("جاري ترتيب الجدول حسب الأولوية... - Sorting table by priority...");
    patientTable->sortItems(6, Qt::DescendingOrder); // Sort by priority column
    updateDisplay("تم ترتيب الجدول بنجاح - Table sorted successfully");
}

void ProfessionalEmergencyGUI::exportPatientData() {
    updateDisplay("وظيفة تصدير البيانات قيد التطوير... - Data export function under development...");
}

void ProfessionalEmergencyGUI::showAboutDialog() {
    QString aboutText = QString(
        "نظام إدارة الطوارئ المتقدم\n"
        "Advanced Emergency Management System\n\n"
        "الجامعة: %1\n"
        "University: %1\n\n"
        "فريق العمل:\n"
        "Development Team:\n"
        "%2\n\n"
        "المشرف: Ahmed Salama\n"
        "Supervisor: Ahmed Salama\n\n"
        "الإصدار: 1.0\n"
        "Version: 1.0"
    ).arg(universityName).arg(teamMembers);
    
    QMessageBox::about(this, "حول البرنامج - About", aboutText);
}

void ProfessionalEmergencyGUI::viewPatientQueue() {
    updateDisplay("تحميل قائمة الانتظار... - Loading patient queue...");
    updatePatientTable();
}

void ProfessionalEmergencyGUI::updatePatientTable() {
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
            patientTable->setItem(row, 5, new QTableWidgetItem("Severity")); // Would be stored in database
            patientTable->setItem(row, 6, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
            patientTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
        }
        
        updateDisplay(QString("تم تحميل %1 مريض - Loaded %1 patients").arg(patients.size()));
            
    } catch (const exception& e) {
        updateDisplay(QString("خطأ في تحميل قائمة الانتظار: %1 - Error loading patient queue: %1")
            .arg(e.what()));
    }
}

void ProfessionalEmergencyGUI::addPatientToTable(const Patient& patient) {
    int row = patientTable->rowCount();
    patientTable->insertRow(row);
    
    patientTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
    patientTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
    patientTable->setItem(row, 2, new QTableWidgetItem(QString::number(patient.getAge())));
    patientTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patient.getGender())));
    patientTable->setItem(row, 4, new QTableWidgetItem("Symptoms")); // Would be stored in database
    patientTable->setItem(row, 5, new QTableWidgetItem("Severity")); // Would be stored in database
    patientTable->setItem(row, 6, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
    patientTable->setItem(row, 7, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
}

void ProfessionalEmergencyGUI::exitApplication() {
    int reply = QMessageBox::question(this, "تأكيد الخروج - Confirm Exit", 
                                 "هل أنت متأكد من الخروج من البرنامج؟\nAre you sure you want to exit?",
                                 QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        close();
    }
}

void ProfessionalEmergencyGUI::updateHardwareStatus() {
    try {
        if (hardwareDevice->isDeviceConnected()) {
            hardwareStatusLabel->setText("حالة الهاردوير: متصل - Hardware Status: Connected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; font-size: 12px; }");
        } else {
            hardwareStatusLabel->setText("حالة الهاردوير: غير متصل - Hardware Status: Disconnected");
            hardwareStatusLabel->setStyleSheet("QLabel { color: #FF9800; font-weight: bold; font-size: 12px; }");
        }
    } catch (const exception& e) {
        hardwareStatusLabel->setText("خطأ في فحص الهاردوير - Hardware check error");
        hardwareStatusLabel->setStyleSheet("QLabel { color: #F44336; font-weight: bold; font-size: 12px; }");
    }
}

void ProfessionalEmergencyGUI::updateDisplay(const QString& message) {
    statusLabel->setText(message);
    statusLabel->setAlignment(Qt::AlignCenter);
}

QString ProfessionalEmergencyGUI::getPatientDisplayText(const Patient& patient) {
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
        ProfessionalEmergencyGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "خطأ في النظام - System Error", 
            QString("حدث خطأ fatal: %1").arg(e.what()));
        return 1;
    }
}
