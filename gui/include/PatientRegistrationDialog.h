#ifndef PATIENTREGISTRATIONDIALOG_H
#define PATIENTREGISTRATIONDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSpinBox>

using namespace std;
#include <QtWidgets/QComboBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QCheckBox>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"
#include "../include/EmergencySorter.h"

class SymptomWidget;

class PatientRegistrationDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientRegistrationDialog(DatabaseManager* dbManager, EmergencySorter* sorter, QWidget *parent = nullptr);
    ~PatientRegistrationDialog();

private slots:
    void addSymptom();
    void removeSymptom();
    void clearAllSymptoms();
    void validateAndRegister();
    void onSymptomSeverityChanged();
    void onPatientDataChanged();
    
    // Auto-completion and suggestions
    void onSymptomTextChanged();
    void showSymptomSuggestions();

private:
    void setupUI();
    void setupPatientInfoGroup();
    void setupSymptomsGroup();
    void setupButtonGroup();
    void setupConnections();
    void applyStyleSheet();
    
    // UI Components
    QVBoxLayout *m_mainLayout;
    QScrollArea *m_scrollArea;
    QWidget *m_contentWidget;
    
    // Patient Information
    QGroupBox *m_patientInfoGroupBox;
    QLineEdit *m_nameLineEdit;
    QSpinBox *m_ageSpinBox;
    QComboBox *m_genderComboBox;
    QLineEdit *m_phoneLineEdit;
    QLineEdit *m_addressLineEdit;
    QLineEdit *m_emergencyContactLineEdit;
    QLineEdit *m_emergencyPhoneLineEdit;
    
    // Symptoms
    QGroupBox *m_symptomsGroupBox;
    QVBoxLayout *m_symptomsLayout;
    QWidget *m_symptomsListWidget;
    QVBoxLayout *m_symptomsListLayout;
    
    QLineEdit *m_symptomLineEdit;
    QSlider *m_severitySlider;
    QLabel *m_severityValueLabel;
    QPushButton *m_addSymptomButton;
    QPushButton *m_clearSymptomsButton;
    
    // Symptom widgets list
    QList<SymptomWidget*> m_symptomWidgets;
    
    // Buttons
    QHBoxLayout *m_buttonLayout;
    QPushButton *m_registerButton;
    QPushButton *m_cancelButton;
    QPushButton *m_resetButton;
    
    // Status
    QLabel *m_statusLabel;
    QLabel *m_validationLabel;
    
    // Backend
    DatabaseManager *m_databaseManager;
    EmergencySorter *m_emergencySorter;
    
    // State
    bool m_isValid;
    
    // Helper methods
    void resetForm();
    void validateForm();
    Patient createPatientFromForm();
    void updateSeverityLabel(int value);
    void showValidationMessage(const QString& message, bool isError = false);
    void animateSuccess();
    void animateError();
    
    // Symptom management
    void addSymptomToList(const QString& symptom, int severity);
    void removeSymptomFromList(SymptomWidget* widget);
    void updateSymptomList();
    QStringList getSymptomSuggestions(const QString& partialText);
};

// Symptom widget for individual symptoms
class SymptomWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SymptomWidget(const QString& symptom, int severity, QWidget *parent = nullptr);
    
    QString getSymptom() const;
    int getSeverity() const;
    void updateSeverity(int newSeverity);

signals:
    void removeRequested(SymptomWidget* widget);
    void severityChanged();

private slots:
    void onRemoveClicked();
    void onSeverityChanged(int value);

private:
    void setupUI();
    void updateSeverityLabel();
    
    QHBoxLayout *m_layout;
    QLabel *m_symptomLabel;
    QSlider *m_severitySlider;
    QLabel *m_severityLabel;
    QPushButton *m_removeButton;
    
    QString m_symptom;
    int m_severity;
};

#endif // PATIENTREGISTRATIONDIALOG_H
