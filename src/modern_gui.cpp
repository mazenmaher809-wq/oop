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
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QPalette>
#include <QFontDatabase>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

class ModernPatientDialog : public QDialog {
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
    QLabel* titleLabel;
    
public:
    ModernPatientDialog(QWidget* parent = nullptr);
    ~ModernPatientDialog();
    
    Patient getPatientData() const;
    QString getSymptoms() const;
    QString getDoctorName() const;
    bool isHardwareMode() const;
    VitalSigns getVitalSigns() const;
    bool validateInput() const;
    
private:
    void applyModernStyling();
    void setupModernLayout();
};

ModernPatientDialog::ModernPatientDialog(QWidget* parent) 
    : QDialog(parent) {
    setWindowTitle("Patient Registration - تسجيل مريض جديد");
    setModal(true);
    resize(600, 550);
    
    applyModernStyling();
    setupModernLayout();
    
    // Initially hide hardware group
    hardwareGroup->setVisible(false);
    
    // Connect signals using modern lambdas
    connect(dataEntryModeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), 
            [this]() { 
                bool hardwareMode = isHardwareMode();
                hardwareGroup->setVisible(hardwareMode);
            });
    
    connect(registerBtn, &QPushButton::clicked, [this]() {
        if (!validateInput()) {
            QMessageBox::warning(this, "Input Error - خطأ في الإدخال", 
                             "Please verify all entered data - الرجاء التحقق من جميع البيانات المدخلة");
            return;
        }
        accept();
    });
    
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

ModernPatientDialog::~ModernPatientDialog() {}

void ModernPatientDialog::applyModernStyling() {
    // Modern dialog styling
    setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #f8f9fa, stop:1 #e9ecef);"
        "    border: 2px solid #dee2e6;"
        "    border-radius: 15px;"
        "}"
        "QGroupBox {"
        "    background: white;"
        "    border: 2px solid #e9ecef;"
        "    border-radius: 12px;"
        "    margin-top: 15px;"
        "    padding-top: 20px;"
        "    font-weight: bold;"
        "    color: #495057;"
        "}"
        "QGroupBox::title {"
        "    subcontrol-origin: margin;"
        "    left: 20px;"
        "    padding: 0 10px 0 10px;"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    color: white;"
        "    border-radius: 8px;"
        "    padding: 5px 15px;"
        "}"
        "QLabel {"
        "    color: #495057;"
        "    font-size: 13px;"
        "    font-weight: 500;"
        "}"
        "QLineEdit, QSpinBox, QComboBox {"
        "    background: white;"
        "    border: 2px solid #e9ecef;"
        "    border-radius: 8px;"
        "    padding: 12px;"
        "    font-size: 14px;"
        "    color: #495057;"
        "}"
        "QLineEdit:focus, QSpinBox:focus, QComboBox:focus {"
        "    border: 2px solid #667eea;"
        "    background: #f8f9ff;"
        "}"
        "QPushButton {"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 8px;"
        "    padding: 12px 24px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    text-transform: uppercase;"
        "}"
        "QPushButton:hover {"
        "    background: linear-gradient(45deg, #5a6fd8 0%, #6a4190 100%);"
        "    transform: translateY(-2px);"
        "}"
        "QPushButton:pressed {"
        "    background: linear-gradient(45deg, #4e5fc6 0%, #5e377e 100%);"
        "    transform: translateY(0px);"
        "}"
    );
}

void ModernPatientDialog::setupModernLayout() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(25, 25, 25, 25);
    
    // Modern title
    titleLabel = new QLabel("🏥 Patient Registration - تسجيل مريض جديد");
    titleLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 24px;"
        "    font-weight: bold;"
        "    color: #2c3e50;"
        "    padding: 15px;"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    color: white;"
        "    border-radius: 10px;"
        "    text-align: center;"
        "}"
    );
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    // Patient Information Group
    QGroupBox* patientGroup = new QGroupBox("📋 Patient Information - معلومات المريض");
    QFormLayout* patientLayout = new QFormLayout(patientGroup);
    patientLayout->setSpacing(15);
    patientLayout->setContentsMargins(20, 25, 20, 20);
    
    nameEdit = new QLineEdit();
    nameEdit->setPlaceholderText("👤 Enter full patient name - أدخل اسم المريض الكامل");
    
    ageSpinBox = new QSpinBox();
    ageSpinBox->setRange(0, 120);
    ageSpinBox->setSuffix(" years - سنة");
    
    genderCombo = new QComboBox();
    genderCombo->addItems({"👨 Male - ذكر", "👩 Female - أنثى"});
    
    symptomsEdit = new QLineEdit();
    symptomsEdit->setPlaceholderText("🔍 Enter main symptoms - أدخل الأعراض الرئيسية");
    
    severityCombo = new QComboBox();
    severityCombo->addItems({"🟢 Normal - عادي", "🟡 Moderate - متوسط", "🔴 Critical - خطير"});
    
    dataEntryModeCombo = new QComboBox();
    dataEntryModeCombo->addItems({"✍️ Manual Entry - إدخال يدوي", "🖥️ Hardware Device - جهاز الهاردوير"});
    
    doctorNameEdit = new QLineEdit();
    doctorNameEdit->setPlaceholderText("👨‍⚕️ Enter doctor name - أدخل اسم الطبيب");
    
    patientLayout->addRow("📝 Full Name - الاسم الكامل:", nameEdit);
    patientLayout->addRow("🎂 Age - العمر:", ageSpinBox);
    patientLayout->addRow("⚧ Gender - الجنس:", genderCombo);
    patientLayout->addRow("🤒 Symptoms - الأعراض:", symptomsEdit);
    patientLayout->addRow("⚡ Severity - الخطورة:", severityCombo);
    patientLayout->addRow("📊 Entry Mode - طريقة الإدخال:", dataEntryModeCombo);
    patientLayout->addRow("👨‍⚕️ Doctor - الطبيب:", doctorNameEdit);
    
    // Hardware Data Group
    hardwareGroup = new QGroupBox("🖥️ Hardware Data - بيانات الهاردوير");
    QFormLayout* hardwareLayout = new QFormLayout(hardwareGroup);
    hardwareLayout->setSpacing(15);
    hardwareLayout->setContentsMargins(20, 25, 20, 20);
    
    bpSystolicEdit = new QLineEdit();
    bpSystolicEdit->setPlaceholderText("💓 120");
    bpSystolicEdit->setValidator(new QIntValidator(50, 250, this));
    
    bpDiastolicEdit = new QLineEdit();
    bpDiastolicEdit->setPlaceholderText("💓 80");
    bpDiastolicEdit->setValidator(new QIntValidator(30, 150, this));
    
    oxygenEdit = new QLineEdit();
    oxygenEdit->setPlaceholderText("🫁 98");
    oxygenEdit->setValidator(new QIntValidator(70, 100, this));
    
    temperatureEdit = new QLineEdit();
    temperatureEdit->setPlaceholderText("🌡️ 36.5");
    temperatureEdit->setValidator(new QDoubleValidator(30.0, 45.0, 1, this));
    
    hardwareLayout->addRow("💓 Systolic BP - ضغط الدم الانقباضي:", bpSystolicEdit);
    hardwareLayout->addRow("💓 Diastolic BP - ضغط الدم الانبساطي:", bpDiastolicEdit);
    hardwareLayout->addRow("🫁 Oxygen Level - مستوى الأكسجين:", oxygenEdit);
    hardwareLayout->addRow("🌡️ Temperature - درجة الحرارة:", temperatureEdit);
    
    // Modern buttons
    QWidget* buttonWidget = new QWidget();
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setSpacing(15);
    
    registerBtn = new QPushButton("✅ Register Patient - تسجيل المريض");
    registerBtn->setStyleSheet(
        "QPushButton {"
        "    background: linear-gradient(45deg, #28a745 0%, #20c997 100%);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 8px;"
        "    padding: 12px 24px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    min-width: 200px;"
        "}"
        "QPushButton:hover {"
        "    background: linear-gradient(45deg, #218838 0%, #1ea085 100%);"
        "    transform: translateY(-2px);"
        "}"
    );
    
    cancelBtn = new QPushButton("❌ Cancel - إلغاء");
    cancelBtn->setStyleSheet(
        "QPushButton {"
        "    background: linear-gradient(45deg, #dc3545 0%, #fd7e14 100%);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 8px;"
        "    padding: 12px 24px;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    min-width: 200px;"
        "}"
        "QPushButton:hover {"
        "    background: linear-gradient(45deg, #c82333 0%, #e8590c 100%);"
        "    transform: translateY(-2px);"
        "}"
    );
    
    buttonLayout->addWidget(registerBtn);
    buttonLayout->addWidget(cancelBtn);
    
    // Main layout
    mainLayout->addWidget(patientGroup);
    mainLayout->addWidget(hardwareGroup);
    mainLayout->addWidget(buttonWidget);
}

bool ModernPatientDialog::validateInput() const {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(const_cast<ModernPatientDialog*>(this), "Error - خطأ", "Please enter patient name - الرجاء إدخال اسم المريض");
        nameEdit->setFocus();
        return false;
    }
    
    if (ageSpinBox->value() < 0 || ageSpinBox->value() > 120) {
        QMessageBox::warning(const_cast<ModernPatientDialog*>(this), "Error - خطأ", "Age must be between 0 and 120 - العمر يجب أن يكون بين 0 و 120 سنة");
        ageSpinBox->setFocus();
        return false;
    }
    
    if (symptomsEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(const_cast<ModernPatientDialog*>(this), "Error - خطأ", "Please enter symptoms - الرجاء إدخال الأعراض");
        symptomsEdit->setFocus();
        return false;
    }
    
    return true;
}

Patient ModernPatientDialog::getPatientData() const {
    QString gender = genderCombo->currentText().contains("Male") ? "Male" : "Female";
    return Patient(0, nameEdit->text().toStdString(), ageSpinBox->value(), gender.toStdString());
}

QString ModernPatientDialog::getSymptoms() const {
    return symptomsEdit->text();
}

QString ModernPatientDialog::getDoctorName() const {
    return doctorNameEdit->text();
}

bool ModernPatientDialog::isHardwareMode() const {
    return dataEntryModeCombo->currentText().contains("Hardware");
}

VitalSigns ModernPatientDialog::getVitalSigns() const {
    VitalSigns vitals;
    vitals.bloodPressureSystolic = bpSystolicEdit->text().toDouble();
    vitals.bloodPressureDiastolic = bpDiastolicEdit->text().toDouble();
    vitals.oxygenLevel = oxygenEdit->text().toDouble();
    vitals.temperature = temperatureEdit->text().toDouble();
    vitals.timestamp = time(nullptr);
    return vitals;
}

class ModernEmergencyGUI : public QMainWindow {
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
    
    // Modern UI elements
    QFrame* headerFrame;
    QFrame* statusFrame;

public:
    ModernEmergencyGUI(QWidget* parent = nullptr);
    ~ModernEmergencyGUI();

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
    void setupModernHeader();
    void setupModernPatientTable();
    void setupModernButtons();
    void setupModernStatusBar();
    int getSeverityLevel(const QString& severity) const;
    QString getTriageLevel(const Patient& patient) const;
    void addModernEffects();
};

ModernEmergencyGUI::ModernEmergencyGUI(QWidget* parent) 
    : QMainWindow(parent) {
    
    setWindowTitle("Emergency Management System - نظام إدارة الطوارئ");
    setMinimumSize(1200, 800);
    resize(1400, 900);
    
    // Initialize team and university info
    teamMembers = "Fady Ahmed - Mazen Mohammed Maher - Ibrahim Hisham Ahmed - Hana Abdallah Abdelrazeq";
    universityName = "🎓 Innovation University";
    supervisorName = "👨‍🏫 Ahmed Salama";
    
    // Initialize system components
    databaseManager = new DatabaseManager();
    aiAnalyzer = new AISymptomAnalyzer();
    emergencySorter = new EmergencySorter(databaseManager, aiAnalyzer);
    hardwareDevice = new HardwareDevice();
    
    setupUI();
    connectSignals();
    applyModernStyling();
    addModernEffects();
    
    // Hardware status timer
    hardwareTimer = new QTimer(this);
    connect(hardwareTimer, &QTimer::timeout, this, &ModernEmergencyGUI::updateHardwareStatus);
    hardwareTimer->start(2000); // Update every 2 seconds
    
    updateDisplay("🚀 Advanced Emergency Management System initialized successfully! - تم تهيئة نظام إدارة الطوارئ المتقدم بنجاح!");
}

ModernEmergencyGUI::~ModernEmergencyGUI() {
    delete databaseManager;
    delete aiAnalyzer;
    delete emergencySorter;
    delete hardwareDevice;
}

void ModernEmergencyGUI::setupUI() {
    centralWidget = new QWidget();
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(25, 25, 25, 25);
    
    setupModernHeader();
    setupModernPatientTable();
    setupModernButtons();
    setupModernStatusBar();
    
    // Add table to main layout
    mainLayout->addWidget(patientTable);
    
    // Add buttons to main layout
    QHBoxLayout* buttonContainer = new QHBoxLayout();
    buttonContainer->setSpacing(15);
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
    mainLayout->addWidget(statusFrame);
}

void ModernEmergencyGUI::applyModernStyling() {
    // Modern main window styling
    setStyleSheet(
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #667eea 0%, stop:1 #764ba2 100%);"
        "}"
        "QWidget#centralWidget {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #f8f9fa, stop:1 #e9ecef);"
        "    border-radius: 15px;"
        "}"
        "QFrame {"
        "    background: white;"
        "    border: 2px solid #e9ecef;"
        "    border-radius: 12px;"
        "    padding: 15px;"
        "}"
        "QLabel {"
        "    color: #495057;"
        "    font-size: 14px;"
        "    font-weight: 500;"
        "}"
        "QTableWidget {"
        "    background: white;"
        "    border: 2px solid #e9ecef;"
        "    border-radius: 12px;"
        "    gridline-color: #f8f9fa;"
        "    selection-background-color: #667eea;"
        "    selection-color: white;"
        "    alternate-background-color: #f8f9fa;"
        "}"
        "QTableWidget::item {"
        "    padding: 10px;"
        "    border: none;"
        "}"
        "QHeaderView::section {"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    color: white;"
        "    padding: 12px;"
        "    font-weight: bold;"
        "    border: none;"
        "}"
        "QScrollBar:vertical {"
        "    background: #f8f9fa;"
        "    width: 12px;"
        "    border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #667eea;"
        "    border-radius: 6px;"
        "}"
    );
}

void ModernEmergencyGUI::setupModernHeader() {
    headerFrame = new QFrame();
    headerFrame->setObjectName("headerFrame");
    QVBoxLayout* headerLayout = new QVBoxLayout(headerFrame);
    headerLayout->setSpacing(15);
    
    // Modern title with gradient
    titleLabel = new QLabel("🏥 Advanced Emergency Management System\nنظام إدارة الطوارئ المتقدم");
    titleLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 28px;"
        "    font-weight: bold;"
        "    color: white;"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    padding: 20px;"
        "    border-radius: 12px;"
        "    text-align: center;"
        "}"
    );
    titleLabel->setAlignment(Qt::AlignCenter);
    
    // University name with modern styling
    universityLabel = new QLabel(universityName);
    universityLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 18px;"
        "    font-weight: bold;"
        "    color: #667eea;"
        "    padding: 10px;"
        "    background: linear-gradient(45deg, #f8f9fa 0%, #e9ecef 100%);"
        "    border-radius: 8px;"
        "    text-align: center;"
        "}"
    );
    universityLabel->setAlignment(Qt::AlignCenter);
    
    // Team info with modern styling
    teamLabel = new QLabel(QString("👥 Development Team: %1\n👨‍🏫 Supervisor: %2").arg(teamMembers).arg(supervisorName));
    teamLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 13px;"
        "    color: #6c757d;"
        "    padding: 10px;"
        "    background: #f8f9fa;"
        "    border-radius: 8px;"
        "    text-align: center;"
        "}"
    );
    teamLabel->setAlignment(Qt::AlignCenter);
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(universityLabel);
    headerLayout->addWidget(teamLabel);
}

void ModernEmergencyGUI::setupModernPatientTable() {
    patientTable = new QTableWidget();
    patientTable->setColumnCount(7);
    patientTable->setHorizontalHeaderLabels({
        "🆔 ID", 
        "👤 Full Name - الاسم الكامل", 
        "🎂 Age - العمر", 
        "⚧ Gender - الجنس", 
        "🤒 Symptoms - الأعراض",
        "⚡ Priority - الأولوية", 
        "🏥 Triage - التقييم"
    });
    
    // Table styling
    patientTable->setAlternatingRowColors(true);
    patientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    patientTable->setSelectionMode(QAbstractItemView::SingleSelection);
    patientTable->setSortingEnabled(true);
    patientTable->setMinimumHeight(350);
    
    // Set column widths
    patientTable->setColumnWidth(0, 60);   // ID
    patientTable->setColumnWidth(1, 220);  // Name
    patientTable->setColumnWidth(2, 80);   // Age
    patientTable->setColumnWidth(3, 100);  // Gender
    patientTable->setColumnWidth(4, 250);  // Symptoms
    patientTable->setColumnWidth(5, 100);  // Priority
    patientTable->setColumnWidth(6, 120);  // Triage
}

void ModernEmergencyGUI::setupModernButtons() {
    registerPatientBtn = new QPushButton("👤 New Patient - مريض جديد");
    vitalSignsBtn = new QPushButton("💓 Vital Signs - العلامات الحيوية");
    aiAnalysisBtn = new QPushButton("🤖 AI Analysis - تحليل الذكاء الاصطناعي");
    patientQueueBtn = new QPushButton("📋 View Queue - عرض الانتظار");
    searchPatientBtn = new QPushButton("🔍 Search Patient - البحث عن مريض");
    updatePatientBtn = new QPushButton("✏️ Edit Patient - تعديل مريض");
    deletePatientBtn = new QPushButton("🗑️ Delete Patient - حذف مريض");
    sortTableBtn = new QPushButton("📊 Sort Table - ترتيب الجدول");
    aboutBtn = new QPushButton("ℹ️ About - حول البرنامج");
    exitBtn = new QPushButton("🚪 Exit - خروج");
    
    // Modern button styling
    QString modernButtonStyle = 
        "QPushButton {"
        "    background: linear-gradient(45deg, #667eea 0%, #764ba2 100%);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 8px;"
        "    padding: 12px 16px;"
        "    font-size: 12px;"
        "    font-weight: bold;"
        "    min-width: 140px;"
        "    min-height: 40px;"
        "}"
        "QPushButton:hover {"
        "    background: linear-gradient(45deg, #5a6fd8 0%, #6a4190 100%);"
        "    transform: translateY(-2px);"
        "}"
        "QPushButton:pressed {"
        "    background: linear-gradient(45deg, #4e5fc6 0%, #5e377e 100%);"
        "    transform: translateY(0px);"
        "}";
    
    registerPatientBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#28a745").replace("#764ba2", "#20c997"));
    vitalSignsBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#fd7e14").replace("#764ba2", "#e8590c"));
    aiAnalysisBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#6f42c1").replace("#764ba2", "#5a32a3"));
    patientQueueBtn->setStyleSheet(modernButtonStyle);
    searchPatientBtn->setStyleSheet(modernButtonStyle);
    updatePatientBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#ffc107").replace("#764ba2", "#e0a800"));
    deletePatientBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#dc3545").replace("#764ba2", "#c82333"));
    sortTableBtn->setStyleSheet(modernButtonStyle);
    aboutBtn->setStyleSheet(modernButtonStyle);
    exitBtn->setStyleSheet(modernButtonStyle.replace("#667eea", "#6c757d").replace("#764ba2", "#5a6268"));
}

void ModernEmergencyGUI::setupModernStatusBar() {
    statusFrame = new QFrame();
    statusFrame->setObjectName("statusFrame");
    QHBoxLayout* statusLayout = new QHBoxLayout(statusFrame);
    
    hardwareStatusLabel = new QLabel("🖥️ Hardware Status: Disconnected - حالة الهاردوير: غير متصل");
    hardwareStatusLabel->setStyleSheet(
        "QLabel {"
        "    color: #fd7e14;"
        "    font-weight: bold;"
        "    font-size: 13px;"
        "    padding: 8px 15px;"
        "    background: #fff3cd;"
        "    border-radius: 6px;"
        "}"
    );
    
    statusLayout->addWidget(hardwareStatusLabel);
    statusLayout->addStretch();
}

void ModernEmergencyGUI::addModernEffects() {
    // Add shadow effects to frames
    QGraphicsDropShadowEffect* headerShadow = new QGraphicsDropShadowEffect();
    headerShadow->setBlurRadius(15);
    headerShadow->setColor(QColor(0, 0, 0, 30));
    headerShadow->setOffset(0, 3);
    headerFrame->setGraphicsEffect(headerShadow);
    
    QGraphicsDropShadowEffect* statusShadow = new QGraphicsDropShadowEffect();
    statusShadow->setBlurRadius(10);
    statusShadow->setColor(QColor(0, 0, 0, 20));
    statusShadow->setOffset(0, 2);
    statusFrame->setGraphicsEffect(statusShadow);
}

void ModernEmergencyGUI::connectSignals() {
    connect(registerPatientBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(vitalSignsBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("💓 Measuring vital signs... - جاري قياس العلامات الحيوية..."); 
    });
    connect(aiAnalysisBtn, &QPushButton::clicked, [this]() { showPatientDialog(); });
    connect(patientQueueBtn, &QPushButton::clicked, [this]() { updatePatientTable(); });
    connect(searchPatientBtn, &QPushButton::clicked, [this]() { 
        updateDisplay("🔍 Search function under development... - وظيفة البحث قيد التطوير..."); 
    });
    connect(updatePatientBtn, &QPushButton::clicked, [this]() { editSelectedPatient(); });
    connect(deletePatientBtn, &QPushButton::clicked, [this]() { deleteSelectedPatient(); });
    connect(sortTableBtn, &QPushButton::clicked, [this]() { sortPatientTable(); });
    connect(aboutBtn, &QPushButton::clicked, [this]() { showAboutDialog(); });
    connect(exitBtn, &QPushButton::clicked, [this]() { close(); });
}

void ModernEmergencyGUI::showPatientDialog() {
    ModernPatientDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Patient patient = dialog.getPatientData();
        QString symptoms = dialog.getSymptoms();
        QString doctorName = dialog.getDoctorName();
        
        // Save patient to database
        if (databaseManager->savePatient(patient)) {
            addPatientToTable(patient);
            updateDisplay(QString("✅ Patient registered successfully: %1 - تم تسجيل المريض بنجاح: %1")
                .arg(QString::fromStdString(patient.getName())));
            
            // Perform AI analysis
            if (!symptoms.isEmpty()) {
                analyzePatientCondition(patient, symptoms);
            }
        } else {
            updateDisplay("❌ Failed to register patient - فشل تسجيل المريض");
        }
    }
}

void ModernEmergencyGUI::analyzePatientCondition(const Patient& patient, const QString& symptoms) {
    updateDisplay("🤖 Analyzing symptoms with AI... - جاري تحليل الأعراض باستخدام الذكاء الاصطناعي...");
    
    try {
        // AI Triage Logic
        int severityLevel = getSeverityLevel(symptoms);
        
        // Determine triage level
        QString triageLevel = getTriageLevel(patient);
        
        updateDisplay(QString("🏥 Analysis Result: %1 - Severity: %2 - Triage: %3")
            .arg(QString::fromStdString(patient.getName()))
            .arg(severityLevel)
            .arg(triageLevel));
            
    } catch (const exception& e) {
        updateDisplay(QString("❌ Analysis Error: %1 - خطأ في التحليل: %1")
            .arg(e.what()));
    }
}

int ModernEmergencyGUI::getSeverityLevel(const QString& severity) const {
    if (severity.contains("Critical") || severity.contains("خطير")) {
        return 3; // High priority
    } else if (severity.contains("Moderate") || severity.contains("متوسط")) {
        return 2; // Medium priority
    } else {
        return 1; // Normal priority
    }
}

QString ModernEmergencyGUI::getTriageLevel(const Patient& patient) const {
    int priority = patient.getPriorityScore();
    
    if (priority >= 30) {
        return "🔴 Critical - حرج";
    } else if (priority >= 20) {
        return "🟡 Urgent - عاجل";
    } else if (priority >= 10) {
        return "🟠 Moderate - متوسط";
    } else {
        return "🟢 Normal - عادي";
    }
}

void ModernEmergencyGUI::updatePatientTable() {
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
            patientTable->setItem(row, 4, new QTableWidgetItem("🤒 Symptoms")); // Would be stored in database
            patientTable->setItem(row, 5, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
            patientTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
        }
        
        updateDisplay(QString("📊 Loaded %1 patients successfully - تم تحميل %1 مريض بنجاح").arg(patients.size()));
            
    } catch (const exception& e) {
        updateDisplay(QString("❌ Error loading patient queue: %1 - خطأ في تحميل قائمة الانتظار: %1")
            .arg(e.what()));
    }
}

void ModernEmergencyGUI::addPatientToTable(const Patient& patient) {
    int row = patientTable->rowCount();
    patientTable->insertRow(row);
    
    patientTable->setItem(row, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
    patientTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
    patientTable->setItem(row, 2, new QTableWidgetItem(QString::number(patient.getAge())));
    patientTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(patient.getGender())));
    patientTable->setItem(row, 4, new QTableWidgetItem("🤒 Symptoms")); // Would be stored in database
    patientTable->setItem(row, 5, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
    patientTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
}

void ModernEmergencyGUI::editSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        updateDisplay(QString("✏️ Editing patient: %1 - تعديل بيانات المريض: %1").arg(patientName));
    } else {
        updateDisplay("⚠️ Please select a patient to edit - الرجاء اختيار مريض للتعديل");
    }
}

void ModernEmergencyGUI::deleteSelectedPatient() {
    int currentRow = patientTable->currentRow();
    if (currentRow >= 0) {
        QString patientName = patientTable->item(currentRow, 1)->text();
        int reply = QMessageBox::question(this, "Confirm Delete - تأكيد الحذف", 
                                     QString("Are you sure you want to delete patient: %1؟\nهل أنت متأكد من حذف المريض: %1؟")
                                     .arg(patientName),
                                     QMessageBox::Yes | QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            patientTable->removeRow(currentRow);
            updateDisplay(QString("🗑️ Patient deleted successfully: %1 - تم حذف المريض بنجاح: %1").arg(patientName));
        }
    } else {
        updateDisplay("⚠️ Please select a patient to delete - الرجاء اختيار مريض للحذف");
    }
}

void ModernEmergencyGUI::sortPatientTable() {
    updateDisplay("📊 Sorting table by priority... - جاري ترتيب الجدول حسب الأولوية...");
    patientTable->sortItems(5, Qt::DescendingOrder); // Sort by priority column
    updateDisplay("✅ Table sorted successfully - تم ترتيب الجدول بنجاح");
}

void ModernEmergencyGUI::showAboutDialog() {
    QString aboutText = QString(
        "🏥 Advanced Emergency Management System\n"
        "نظام إدارة الطوارئ المتقدم\n\n"
        "🎓 University: %1\n"
        "الجامعة: %1\n\n"
        "👥 Development Team:\n"
        "فريق العمل:\n"
        "%2\n\n"
        "👨‍🏫 Supervisor: %3\n"
        "المشرف: %3\n\n"
        "📦 Version: 1.0\n"
        "الإصدار: 1.0\n\n"
        "💚 Built with modern Qt framework"
    ).arg(universityName).arg(teamMembers).arg(supervisorName);
    
    QMessageBox::about(this, "About - حول البرنامج", aboutText);
}

void ModernEmergencyGUI::updateHardwareStatus() {
    try {
        if (hardwareDevice->isDeviceConnected()) {
            hardwareStatusLabel->setText("🖥️ Hardware Status: Connected - حالة الهاردوير: متصل");
            hardwareStatusLabel->setStyleSheet(
                "QLabel {"
                "    color: #28a745;"
                "    font-weight: bold;"
                "    font-size: 13px;"
                "    padding: 8px 15px;"
                "    background: #d4edda;"
                "    border-radius: 6px;"
                "}"
            );
        } else {
            hardwareStatusLabel->setText("🖥️ Hardware Status: Disconnected - حالة الهاردوير: غير متصل");
            hardwareStatusLabel->setStyleSheet(
                "QLabel {"
                "    color: #fd7e14;"
                "    font-weight: bold;"
                "    font-size: 13px;"
                "    padding: 8px 15px;"
                "    background: #fff3cd;"
                "    border-radius: 6px;"
                "}"
            );
        }
    } catch (const exception& e) {
        hardwareStatusLabel->setText("❌ Hardware check error - خطأ في فحص الهاردوير");
        hardwareStatusLabel->setStyleSheet(
            "QLabel {"
            "    color: #dc3545;"
            "    font-weight: bold;"
            "    font-size: 13px;"
            "    padding: 8px 15px;"
            "    background: #f8d7da;"
            "    border-radius: 6px;"
            "}"
        );
    }
}

void ModernEmergencyGUI::updateDisplay(const QString& message) {
    if (statusLabel) {
        statusLabel->setText(message);
        statusLabel->setAlignment(Qt::AlignCenter);
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    try {
        ModernEmergencyGUI window;
        window.show();
        return app.exec();
    } catch (const exception& e) {
        QMessageBox::critical(nullptr, "System Error - خطأ في النظام", 
            QString("Fatal error occurred: %1").arg(e.what()));
        return 1;
    }
}
