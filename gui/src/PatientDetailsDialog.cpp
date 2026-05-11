#include "../include/PatientDetailsDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QFileDialog>
#include <QtCore/QDateTime>
#include <QtCore/QTimer>

using namespace std;

PatientDetailsDialog::PatientDetailsDialog(const Patient& patient, DatabaseManager* dbManager, QWidget *parent)
    : QDialog(parent)
    , m_mainLayout(nullptr)
    , m_detailsLayout(nullptr)
    , m_buttonLayout(nullptr)
    , m_patientIdLabel(nullptr)
    , m_nameLabel(nullptr)
    , m_ageLabel(nullptr)
    , m_genderLabel(nullptr)
    , m_triageLabel(nullptr)
    , m_priorityLabel(nullptr)
    , m_arrivalTimeLabel(nullptr)
    , m_vitalSignsGroup(nullptr)
    , m_bloodPressureLabel(nullptr)
    , m_oxygenLevelLabel(nullptr)
    , m_temperatureLabel(nullptr)
    , m_heartRateLabel(nullptr)
    , m_oxygenLevelBar(nullptr)
    , m_medicalGroup(nullptr)
    , m_symptomsArea(nullptr)
    , m_diagnosisArea(nullptr)
    , m_aiConfidenceLabel(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
    , m_printButton(nullptr)
    , m_refreshButton(nullptr)
    , m_patient(patient)
    , m_databaseManager(dbManager)
    , m_isUpdating(false)
{
    setupUI();
    setWindowTitle("Patient Details");
    setModal(true);
    resize(800, 700);
}

PatientDetailsDialog::~PatientDetailsDialog() {
}

void PatientDetailsDialog::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    
    // Patient basic information
    QGroupBox* basicGroup = new QGroupBox("Patient Information", this);
    m_detailsLayout = new QGridLayout(basicGroup);
    
    // Create labels for basic info
    m_detailsLayout->addWidget(new QLabel("Patient ID:"), 0, 0);
    m_patientIdLabel = new QLabel(QString::number(m_patient.getPatientId()), this);
    m_patientIdLabel->setStyleSheet("font-weight: bold; color: #2c3e50; font-size: 14px;");
    m_detailsLayout->addWidget(m_patientIdLabel, 0, 1);
    
    m_detailsLayout->addWidget(new QLabel("Name:"), 1, 0);
    m_nameLabel = new QLabel(QString::fromStdString(m_patient.getName()), this);
    m_nameLabel->setStyleSheet("font-weight: bold; color: #2c3e50; font-size: 16px;");
    m_detailsLayout->addWidget(m_nameLabel, 1, 1);
    
    m_detailsLayout->addWidget(new QLabel("Age:"), 2, 0);
    m_ageLabel = new QLabel(QString::number(m_patient.getAge()), this);
    m_ageLabel->setStyleSheet("font-weight: bold; color: #34495e; font-size: 14px;");
    m_detailsLayout->addWidget(m_ageLabel, 2, 1);
    
    m_detailsLayout->addWidget(new QLabel("Gender:"), 3, 0);
    m_genderLabel = new QLabel(QString::fromStdString(m_patient.getGender()), this);
    m_genderLabel->setStyleSheet("font-weight: bold; color: #34495e; font-size: 14px;");
    m_detailsLayout->addWidget(m_genderLabel, 3, 1);
    
    m_detailsLayout->addWidget(new QLabel("Triage Level:"), 4, 0);
    m_triageLabel = new QLabel(QString::fromStdString(m_patient.getTriageLevelString()), this);
    m_triageLabel->setStyleSheet("font-weight: bold; color: #e74c3c; font-size: 14px;");
    m_detailsLayout->addWidget(m_triageLabel, 4, 1);
    
    m_detailsLayout->addWidget(new QLabel("Priority Score:"), 5, 0);
    m_priorityLabel = new QLabel(QString::number(m_patient.getPriorityScore()), this);
    m_priorityLabel->setStyleSheet("font-weight: bold; color: #f39c12; font-size: 14px;");
    m_detailsLayout->addWidget(m_priorityLabel, 5, 1);
    
    m_detailsLayout->addWidget(new QLabel("Arrival Time:"), 6, 0);
    time_t arrivalTime = m_patient.getArrivalTime();
    char timeStr[26];
    ctime_s(timeStr, sizeof(timeStr), &arrivalTime);
    m_arrivalTimeLabel = new QLabel(QString(timeStr).trimmed(), this);
    m_arrivalTimeLabel->setStyleSheet("font-weight: bold; color: #34495e; font-size: 14px;");
    m_detailsLayout->addWidget(m_arrivalTimeLabel, 6, 1);
    
    m_mainLayout->addWidget(basicGroup);
    
    // Vital signs group
    displayVitalSigns();
    
    // Medical information group
    displaySymptoms();
    displayAIDiagnosis();
    
    // Buttons
    m_buttonLayout = new QHBoxLayout();
    
    m_editButton = new QPushButton("Edit Patient", this);
    m_editButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
    );
    connect(m_editButton, &QPushButton::clicked, this, &PatientDetailsDialog::onEditClicked);
    m_buttonLayout->addWidget(m_editButton);
    
    m_refreshButton = new QPushButton("Refresh", this);
    m_refreshButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #f39c12;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #e67e22; }"
    );
    connect(m_refreshButton, &QPushButton::clicked, this, &PatientDetailsDialog::onRefreshClicked);
    m_buttonLayout->addWidget(m_refreshButton);
    
    m_printButton = new QPushButton("Print", this);
    m_printButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #229954; }"
    );
    connect(m_printButton, &QPushButton::clicked, this, &PatientDetailsDialog::onPrintClicked);
    m_buttonLayout->addWidget(m_printButton);
    
    m_deleteButton = new QPushButton("Delete Patient", this);
    m_deleteButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #e74c3c;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #c0392b; }"
    );
    connect(m_deleteButton, &QPushButton::clicked, this, &PatientDetailsDialog::onDeleteClicked);
    m_buttonLayout->addWidget(m_deleteButton);
    
    m_buttonLayout->addStretch();
    
    QPushButton* closeButton = new QPushButton("Close", this);
    closeButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #95a5a6;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "}"
        "QPushButton:hover { background-color: #7f8c8d; }"
    );
    connect(closeButton, &QPushButton::clicked, this, &QDialog::reject);
    m_buttonLayout->addWidget(closeButton);
    
    m_mainLayout->addLayout(m_buttonLayout);
    
    updatePatientDisplay();
}

void PatientDetailsDialog::displayVitalSigns() {
    m_vitalSignsGroup = new QGroupBox("Vital Signs", this);
    QGridLayout* vitalLayout = new QGridLayout(m_vitalSignsGroup);
    
    VitalSigns vitals = m_patient.getVitalSigns();
    
    // Blood pressure
    vitalLayout->addWidget(new QLabel("Blood Pressure:"), 0, 0);
    m_bloodPressureLabel = new QLabel(
        QString("%1/%2 mmHg").arg(vitals.bloodPressureSystolic).arg(vitals.bloodPressureDiastolic), 
        this);
    m_bloodPressureLabel->setStyleSheet("font-weight: bold; color: #e74c3c; font-size: 16px;");
    vitalLayout->addWidget(m_bloodPressureLabel, 0, 1);
    
    // Oxygen level
    vitalLayout->addWidget(new QLabel("Oxygen Level:"), 1, 0);
    m_oxygenLevelLabel = new QLabel(QString("%1%").arg(vitals.oxygenLevel, 0, 'f', 1), this);
    m_oxygenLevelLabel->setStyleSheet("font-weight: bold; color: #3498db; font-size: 16px;");
    vitalLayout->addWidget(m_oxygenLevelLabel, 1, 1);
    
    // Oxygen level progress bar
    m_oxygenLevelBar = new QProgressBar(this);
    m_oxygenLevelBar->setRange(0, 100);
    m_oxygenLevelBar->setValue(static_cast<int>(vitals.oxygenLevel));
    m_oxygenLevelBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #3498db; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    vitalLayout->addWidget(m_oxygenLevelBar, 1, 2);
    
    // Temperature
    vitalLayout->addWidget(new QLabel("Temperature:"), 2, 0);
    m_temperatureLabel = new QLabel(QString("%1°C").arg(vitals.temperature, 0, 'f', 1), this);
    m_temperatureLabel->setStyleSheet("font-weight: bold; color: #f39c12; font-size: 16px;");
    vitalLayout->addWidget(m_temperatureLabel, 2, 1);
    
    // Heart rate (placeholder)
    vitalLayout->addWidget(new QLabel("Heart Rate:"), 3, 0);
    m_heartRateLabel = new QLabel("N/A", this);
    m_heartRateLabel->setStyleSheet("font-weight: bold; color: #27ae60; font-size: 16px;");
    vitalLayout->addWidget(m_heartRateLabel, 3, 1);
    
    m_mainLayout->addWidget(m_vitalSignsGroup);
}

void PatientDetailsDialog::displaySymptoms() {
    m_medicalGroup = new QGroupBox("Medical Information", this);
    QVBoxLayout* medicalLayout = new QVBoxLayout(m_medicalGroup);
    
    // Symptoms
    medicalLayout->addWidget(new QLabel("Symptoms:"));
    m_symptomsArea = new QTextEdit(this);
    m_symptomsArea->setMaximumHeight(100);
    m_symptomsArea->setReadOnly(true);
    m_symptomsArea->setStyleSheet(
        "QTextEdit {"
        "  background-color: #f8f9fa;"
        "  border: 1px solid #dee2e6;"
        "  border-radius: 4px;"
        "  padding: 8px;"
        "}"
    );
    
    const vector<Symptom>& symptoms = m_patient.getSymptoms();
    QString symptomsText;
    for (size_t i = 0; i < symptoms.size(); ++i) {
        if (i > 0) symptomsText += "\n";
        symptomsText += QString("• %1 (Severity: %2/10)")
                     .arg(QString::fromStdString(symptoms[i].description))
                     .arg(symptoms[i].severity);
    }
    
    if (symptomsText.isEmpty()) {
        symptomsText = "No symptoms recorded";
    }
    
    m_symptomsArea->setPlainText(symptomsText);
    medicalLayout->addWidget(m_symptomsArea);
    
    m_mainLayout->addWidget(m_medicalGroup);
}

void PatientDetailsDialog::displayAIDiagnosis() {
    if (!m_medicalGroup) return;
    
    QVBoxLayout* medicalLayout = qobject_cast<QVBoxLayout*>(m_medicalGroup->layout());
    if (!medicalLayout) return;
    
    // AI Diagnosis
    medicalLayout->addWidget(new QLabel("AI Diagnosis:"));
    m_diagnosisArea = new QTextEdit(this);
    m_diagnosisArea->setMaximumHeight(80);
    m_diagnosisArea->setReadOnly(true);
    m_diagnosisArea->setStyleSheet(
        "QTextEdit {"
        "  background-color: #e8f5e8;"
        "  border: 1px solid #d4ac0d;"
        "  border-radius: 4px;"
        "  padding: 8px;"
        "  font-weight: bold;"
        "}"
    );
    
    string aiDiagnosis = m_patient.getAIDiagnosis();
    if (aiDiagnosis.empty()) {
        m_diagnosisArea->setPlainText("No AI diagnosis available");
    } else {
        m_diagnosisArea->setPlainText(QString::fromStdString(aiDiagnosis));
    }
    
    medicalLayout->addWidget(m_diagnosisArea);
    
    // AI confidence
    m_aiConfidenceLabel = new QLabel("AI Confidence: Not calculated", this);
    m_aiConfidenceLabel->setStyleSheet("color: #f39c12; font-style: italic; padding: 5px;");
    medicalLayout->addWidget(m_aiConfidenceLabel);
}

void PatientDetailsDialog::updatePatientDisplay() {
    if (m_isUpdating) return;
    
    // Reload patient data if database manager is available
    if (m_databaseManager) {
        m_patient = m_databaseManager->loadPatient(m_patient.getPatientId());
    }
    
    // Update all display elements
    m_patientIdLabel->setText(QString::number(m_patient.getPatientId()));
    m_nameLabel->setText(QString::fromStdString(m_patient.getName()));
    m_ageLabel->setText(QString::number(m_patient.getAge()));
    m_genderLabel->setText(QString::fromStdString(m_patient.getGender()));
    m_triageLabel->setText(QString::fromStdString(m_patient.getTriageLevelString()));
    m_priorityLabel->setText(QString::number(m_patient.getPriorityScore()));
    
    time_t arrivalTime = m_patient.getArrivalTime();
    char timeStr[26];
    ctime_s(timeStr, sizeof(timeStr), &arrivalTime);
    m_arrivalTimeLabel->setText(QString(timeStr).trimmed());
    
    // Update vital signs
    VitalSigns vitals = m_patient.getVitalSigns();
    m_bloodPressureLabel->setText(QString("%1/%2 mmHg").arg(vitals.bloodPressureSystolic).arg(vitals.bloodPressureDiastolic));
    m_oxygenLevelLabel->setText(QString("%1%").arg(vitals.oxygenLevel, 0, 'f', 1));
    m_oxygenLevelBar->setValue(static_cast<int>(vitals.oxygenLevel));
    m_temperatureLabel->setText(QString("%1°C").arg(vitals.temperature, 0, 'f', 1));
    
    // Update symptoms
    const vector<Symptom>& symptoms = m_patient.getSymptoms();
    QString symptomsText;
    for (size_t i = 0; i < symptoms.size(); ++i) {
        if (i > 0) symptomsText += "\n";
        symptomsText += QString("• %1 (Severity: %2/10)")
                     .arg(QString::fromStdString(symptoms[i].description))
                     .arg(symptoms[i].severity);
    }
    
    if (symptomsText.isEmpty()) {
        symptomsText = "No symptoms recorded";
    }
    
    m_symptomsArea->setPlainText(symptomsText);
    
    // Update AI diagnosis
    string aiDiagnosis = m_patient.getAIDiagnosis();
    if (aiDiagnosis.empty()) {
        m_diagnosisArea->setPlainText("No AI diagnosis available");
        m_aiConfidenceLabel->setText("AI Confidence: Not calculated");
    } else {
        m_diagnosisArea->setPlainText(QString::fromStdString(aiDiagnosis));
        m_aiConfidenceLabel->setText("AI Confidence: High");
    }
}

void PatientDetailsDialog::onEditClicked() {
    QMessageBox::information(this, "Edit Patient", 
        "Edit functionality would be implemented here.\n\n"
        "This would open the patient registration dialog with current data pre-filled.");
}

void PatientDetailsDialog::onDeleteClicked() {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, 
        "Delete Patient Confirmation", 
        QString("Are you sure you want to delete patient %1 (%2)?\n\nThis action cannot be undone.")
            .arg(m_patient.getPatientId())
            .arg(QString::fromStdString(m_patient.getName())),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        if (m_databaseManager && m_databaseManager->deletePatient(m_patient.getPatientId())) {
            QMessageBox::information(this, "Success", "Patient deleted successfully.");
            accept(); // Close dialog
        } else {
            QMessageBox::critical(this, "Error", "Failed to delete patient.");
        }
    }
}

void PatientDetailsDialog::onPrintClicked() {
    QMessageBox::information(this, "Print", 
        "Print functionality would be implemented here.\n\n"
        "This would generate a printable report of patient information.");
}

void PatientDetailsDialog::onRefreshClicked() {
    if (m_isUpdating) return;
    
    m_isUpdating = true;
    m_refreshButton->setEnabled(false);
    
    // Simulate refresh delay
    QTimer::singleShot(1000, [this]() {
        updatePatientDisplay();
        
        m_isUpdating = false;
        m_refreshButton->setEnabled(true);
        
        QMessageBox::information(this, "Refreshed", "Patient information has been refreshed.");
    });
}
