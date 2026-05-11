#ifndef PATIENTDETAILSDIALOG_H
#define PATIENTDETAILSDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QProgressBar>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"

using namespace std;

class PatientDetailsDialog : public QDialog {
    Q_OBJECT

public:
    explicit PatientDetailsDialog(const Patient& patient, DatabaseManager* dbManager, QWidget *parent = nullptr);
    ~PatientDetailsDialog();

private slots:
    void onEditClicked();
    void onDeleteClicked();
    void onPrintClicked();
    void onRefreshClicked();

private:
    void setupUI();
    void updatePatientDisplay();
    void displayVitalSigns();
    void displaySymptoms();
    void displayAIDiagnosis();

    QVBoxLayout* m_mainLayout;
    QGridLayout* m_detailsLayout;
    QHBoxLayout* m_buttonLayout;
    
    // Patient information
    QLabel* m_patientIdLabel;
    QLabel* m_nameLabel;
    QLabel* m_ageLabel;
    QLabel* m_genderLabel;
    QLabel* m_triageLabel;
    QLabel* m_priorityLabel;
    QLabel* m_arrivalTimeLabel;
    
    // Vital signs
    QGroupBox* m_vitalSignsGroup;
    QLabel* m_bloodPressureLabel;
    QLabel* m_oxygenLevelLabel;
    QLabel* m_temperatureLabel;
    QLabel* m_heartRateLabel;
    QProgressBar* m_oxygenLevelBar;
    
    // Medical information
    QGroupBox* m_medicalGroup;
    QTextEdit* m_symptomsArea;
    QTextEdit* m_diagnosisArea;
    QLabel* m_aiConfidenceLabel;
    
    // Buttons
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_printButton;
    QPushButton* m_refreshButton;
    
    Patient m_patient;
    DatabaseManager* m_databaseManager;
    bool m_isUpdating;
};

#endif // PATIENTDETAILSDIALOG_H
