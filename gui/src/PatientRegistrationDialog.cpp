#include "../include/PatientRegistrationDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QHBoxLayout>
#include <QtCore/QTimer>
#include <QtCore/QPropertyAnimation>
#include <QtGui/QPalette>

using namespace std;

SymptomWidget::SymptomWidget(const QString& symptom, int severity, QWidget *parent)
    : QWidget(parent)
    , m_symptom(symptom)
    , m_severity(severity)
{
    setupUI();
}

void SymptomWidget::setupUI()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setSpacing(8);
    m_layout->setContentsMargins(4, 4, 4, 4);
    
    // Symptom label
    m_symptomLabel = new QLabel(m_symptom);
    m_symptomLabel->setMinimumWidth(150);
    m_layout->addWidget(m_symptomLabel);
    
    // Severity slider
    m_severitySlider = new QSlider(Qt::Horizontal);
    m_severitySlider->setRange(1, 10);
    m_severitySlider->setValue(m_severity);
    m_severitySlider->setMaximumWidth(100);
    connect(m_severitySlider, &QSlider::valueChanged, this, &SymptomWidget::onSeverityChanged);
    m_layout->addWidget(m_severitySlider);
    
    // Severity label
    m_severityLabel = new QLabel(QString::number(m_severity));
    m_severityLabel->setMinimumWidth(20);
    m_layout->addWidget(m_severityLabel);
    
    // Remove button
    m_removeButton = new QPushButton("Remove");
    m_removeButton->setProperty("class", "secondary");
    m_removeButton->setMaximumWidth(80);
    connect(m_removeButton, &QPushButton::clicked, this, &SymptomWidget::onRemoveClicked);
    m_layout->addWidget(m_removeButton);
    
    // Style
    setStyleSheet("QWidget { background: #f8f9fa; border: 1px solid #dee2e6; border-radius: 4px; }");
    
    updateSeverityLabel();
}

QString SymptomWidget::getSymptom() const
{
    return m_symptom;
}

int SymptomWidget::getSeverity() const
{
    return m_severity;
}

void SymptomWidget::updateSeverity(int newSeverity)
{
    m_severity = newSeverity;
    m_severitySlider->setValue(newSeverity);
    updateSeverityLabel();
}

void SymptomWidget::onRemoveClicked()
{
    emit removeRequested(this);
}

void SymptomWidget::onSeverityChanged(int value)
{
    m_severity = value;
    updateSeverityLabel();
    emit severityChanged();
}

void SymptomWidget::updateSeverityLabel()
{
    m_severityLabel->setText(QString::number(m_severity));
    
    // Color code severity
    QString color;
    if (m_severity >= 8) {
        color = "#d32f2f"; // Red
    } else if (m_severity >= 6) {
        color = "#f57c00"; // Orange
    } else if (m_severity >= 4) {
        color = "#fbc02d"; // Yellow
    } else {
        color = "#388e3c"; // Green
    }
    
    m_severityLabel->setStyleSheet(QString("QLabel { color: %1; font-weight: bold; }").arg(color));
}

// PatientRegistrationDialog implementation
PatientRegistrationDialog::PatientRegistrationDialog(DatabaseManager* dbManager, EmergencySorter* sorter, QWidget *parent)
    : QDialog(parent)
    , m_mainLayout(nullptr)
    , m_scrollArea(nullptr)
    , m_contentWidget(nullptr)
    , m_patientInfoGroupBox(nullptr)
    , m_nameLineEdit(nullptr)
    , m_ageSpinBox(nullptr)
    , m_genderComboBox(nullptr)
    , m_phoneLineEdit(nullptr)
    , m_addressLineEdit(nullptr)
    , m_emergencyContactLineEdit(nullptr)
    , m_emergencyPhoneLineEdit(nullptr)
    , m_symptomsGroupBox(nullptr)
    , m_symptomsLayout(nullptr)
    , m_symptomsListWidget(nullptr)
    , m_symptomsListLayout(nullptr)
    , m_symptomLineEdit(nullptr)
    , m_severitySlider(nullptr)
    , m_severityValueLabel(nullptr)
    , m_addSymptomButton(nullptr)
    , m_clearSymptomsButton(nullptr)
    , m_buttonLayout(nullptr)
    , m_registerButton(nullptr)
    , m_cancelButton(nullptr)
    , m_resetButton(nullptr)
    , m_statusLabel(nullptr)
    , m_validationLabel(nullptr)
    , m_databaseManager(dbManager)
    , m_emergencySorter(sorter)
    , m_isValid(false)
{
    setupUI();
    setupConnections();
    applyStyleSheet();
    resetForm();
}

PatientRegistrationDialog::~PatientRegistrationDialog()
{
    // Symptom widgets are automatically deleted by Qt's parent-child system
}

void PatientRegistrationDialog::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(12);
    m_mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // Create scroll area
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    m_contentWidget = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(m_contentWidget);
    contentLayout->setSpacing(12);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    
    // Title
    QLabel *titleLabel = new QLabel("Patient Registration");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    contentLayout->addWidget(titleLabel);
    
    setupPatientInfoGroup();
    contentLayout->addWidget(m_patientInfoGroupBox);
    
    setupSymptomsGroup();
    contentLayout->addWidget(m_symptomsGroupBox);
    
    contentLayout->addStretch();
    
    m_scrollArea->setWidget(m_contentWidget);
    m_mainLayout->addWidget(m_scrollArea);
    
    // Status labels
    m_statusLabel = new QLabel("Ready to register patient");
    m_statusLabel->setProperty("class", "subtitle");
    m_mainLayout->addWidget(m_statusLabel);
    
    m_validationLabel = new QLabel();
    m_validationLabel->setProperty("class", "critical");
    m_validationLabel->setVisible(false);
    m_mainLayout->addWidget(m_validationLabel);
    
    setupButtonGroup();
    m_mainLayout->addLayout(m_buttonLayout);
    
    setWindowTitle("Register New Patient");
    setWindowIcon(QIcon(":/icons/patient.png"));
    setModal(true);
    resize(800, 700);
    setMinimumSize(600, 500);
}

void PatientRegistrationDialog::setupPatientInfoGroup()
{
    m_patientInfoGroupBox = new QGroupBox("Patient Information");
    m_patientInfoGroupBox->setProperty("class", "card");
    
    QFormLayout *formLayout = new QFormLayout(m_patientInfoGroupBox);
    formLayout->setHorizontalSpacing(12);
    formLayout->setVerticalSpacing(8);
    formLayout->setContentsMargins(12, 12, 12, 12);
    
    // Name
    m_nameLineEdit = new QLineEdit();
    m_nameLineEdit->setPlaceholderText("Enter patient's full name");
    formLayout->addRow("Full Name *", m_nameLineEdit);
    
    // Age
    m_ageSpinBox = new QSpinBox();
    m_ageSpinBox->setRange(0, 150);
    m_ageSpinBox->setValue(25);
    formLayout->addRow("Age *", m_ageSpinBox);
    
    // Gender
    m_genderComboBox = new QComboBox();
    m_genderComboBox->addItem("Select Gender");
    m_genderComboBox->addItem("Male");
    m_genderComboBox->addItem("Female");
    m_genderComboBox->addItem("Other");
    formLayout->addRow("Gender *", m_genderComboBox);
    
    // Phone
    m_phoneLineEdit = new QLineEdit();
    m_phoneLineEdit->setPlaceholderText("Enter phone number");
    formLayout->addRow("Phone Number", m_phoneLineEdit);
    
    // Address
    m_addressLineEdit = new QLineEdit();
    m_addressLineEdit->setPlaceholderText("Enter address");
    formLayout->addRow("Address", m_addressLineEdit);
    
    // Emergency Contact
    m_emergencyContactLineEdit = new QLineEdit();
    m_emergencyContactLineEdit->setPlaceholderText("Emergency contact name");
    formLayout->addRow("Emergency Contact", m_emergencyContactLineEdit);
    
    // Emergency Phone
    m_emergencyPhoneLineEdit = new QLineEdit();
    m_emergencyPhoneLineEdit->setPlaceholderText("Emergency contact phone");
    formLayout->addRow("Emergency Phone", m_emergencyPhoneLineEdit);
}

void PatientRegistrationDialog::setupSymptomsGroup()
{
    m_symptomsGroupBox = new QGroupBox("Symptoms");
    m_symptomsGroupBox->setProperty("class", "card");
    
    m_symptomsLayout = new QVBoxLayout(m_symptomsGroupBox);
    m_symptomsLayout->setSpacing(8);
    m_symptomsLayout->setContentsMargins(12, 12, 12, 12);
    
    // Add symptom section
    QHBoxLayout *addSymptomLayout = new QHBoxLayout();
    addSymptomLayout->setSpacing(8);
    
    m_symptomLineEdit = new QLineEdit();
    m_symptomLineEdit->setPlaceholderText("Enter symptom (e.g., chest pain, headache, fever)");
    addSymptomLayout->addWidget(m_symptomLineEdit);
    
    QLabel *severityLabel = new QLabel("Severity:");
    addSymptomLayout->addWidget(severityLabel);
    
    m_severitySlider = new QSlider(Qt::Horizontal);
    m_severitySlider->setRange(1, 10);
    m_severitySlider->setValue(5);
    addSymptomLayout->addWidget(m_severitySlider);
    
    m_severityValueLabel = new QLabel("5");
    m_severityValueLabel->setMinimumWidth(20);
    addSymptomLayout->addWidget(m_severityValueLabel);
    
    m_addSymptomButton = new QPushButton("Add");
    m_addSymptomButton->setIcon(QIcon(":/icons/add.png"));
    m_addSymptomButton->setProperty("class", "secondary");
    addSymptomLayout->addWidget(m_addSymptomButton);
    
    m_symptomsLayout->addLayout(addSymptomLayout);
    
    // Symptoms list
    m_symptomsListWidget = new QWidget();
    m_symptomsListLayout = new QVBoxLayout(m_symptomsListWidget);
    m_symptomsListLayout->setSpacing(4);
    m_symptomsListLayout->setContentsMargins(0, 0, 0, 0);
    m_symptomsLayout->addWidget(m_symptomsListWidget);
    
    // Clear symptoms button
    m_clearSymptomsButton = new QPushButton("Clear All Symptoms");
    m_clearSymptomsButton->setProperty("class", "secondary");
    m_symptomsLayout->addWidget(m_clearSymptomsButton);
}

void PatientRegistrationDialog::setupButtonGroup()
{
    m_buttonLayout = new QHBoxLayout();
    m_buttonLayout->setSpacing(8);
    
    m_resetButton = new QPushButton("Reset Form");
    m_resetButton->setProperty("class", "secondary");
    m_buttonLayout->addWidget(m_resetButton);
    
    m_buttonLayout->addStretch();
    
    m_cancelButton = new QPushButton("Cancel");
    m_cancelButton->setProperty("class", "secondary");
    m_buttonLayout->addWidget(m_cancelButton);
    
    m_registerButton = new QPushButton("Register Patient");
    m_registerButton->setProperty("class", "primary");
    m_registerButton->setMinimumHeight(40);
    m_buttonLayout->addWidget(m_registerButton);
}

void PatientRegistrationDialog::setupConnections()
{
    // Symptom management
    connect(m_addSymptomButton, &QPushButton::clicked, this, &PatientRegistrationDialog::addSymptom);
    connect(m_clearSymptomsButton, &QPushButton::clicked, this, &PatientRegistrationDialog::clearAllSymptoms);
    connect(m_severitySlider, &QSlider::valueChanged, this, &PatientRegistrationDialog::updateSeverityLabel);
    connect(m_symptomLineEdit, &QLineEdit::textChanged, this, &PatientRegistrationDialog::onSymptomTextChanged);
    
    // Form data changes
    connect(m_nameLineEdit, &QLineEdit::textChanged, this, &PatientRegistrationDialog::onPatientDataChanged);
    connect(m_ageSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &PatientRegistrationDialog::onPatientDataChanged);
    connect(m_genderComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PatientRegistrationDialog::onPatientDataChanged);
    
    // Buttons
    connect(m_registerButton, &QPushButton::clicked, this, &PatientRegistrationDialog::validateAndRegister);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_resetButton, &QPushButton::clicked, this, &PatientRegistrationDialog::resetForm);
    
    // Enter key in symptom field
    connect(m_symptomLineEdit, &QLineEdit::returnPressed, this, &PatientRegistrationDialog::addSymptom);
}

void PatientRegistrationDialog::applyStyleSheet()
{
    // Additional styling if needed beyond the main stylesheet
}

void PatientRegistrationDialog::addSymptom()
{
    QString symptom = m_symptomLineEdit->text().trimmed();
    if (symptom.isEmpty()) {
        showValidationMessage("Please enter a symptom", true);
        return;
    }
    
    int severity = m_severitySlider->value();
    addSymptomToList(symptom, severity);
    
    // Clear input
    m_symptomLineEdit->clear();
    m_severitySlider->setValue(5);
    
    m_statusLabel->setText(QString("Added symptom: %1 (Severity: %2)").arg(symptom).arg(severity));
    validateForm();
}

void PatientRegistrationDialog::removeSymptom()
{
    SymptomWidget *widget = qobject_cast<SymptomWidget*>(sender());
    if (widget) {
        removeSymptomFromList(widget);
    }
}

void PatientRegistrationDialog::clearAllSymptoms()
{
    for (SymptomWidget *widget : m_symptomWidgets) {
        widget->deleteLater();
    }
    m_symptomWidgets.clear();
    updateSymptomList();
    m_statusLabel->setText("All symptoms cleared");
    validateForm();
}

void PatientRegistrationDialog::validateAndRegister()
{
    if (!validateForm()) {
        return;
    }
    
    try {
        Patient patient = createPatientFromForm();
        
        // Perform triage
        m_emergencySorter->triageNewPatient(patient);
        
        // Save to database
        if (m_databaseManager->savePatient(patient)) {
            m_statusLabel->setText("Patient registered successfully!");
            animateSuccess();
            
            QMessageBox::information(this, "Success", 
                QString("Patient %1 (ID: %2) has been registered successfully.")
                .arg(QString::fromStdString(patient.getName()))
                .arg(patient.getPatientId()));
            
            accept();
        } else {
            showValidationMessage("Failed to save patient to database", true);
            animateError();
        }
    } catch (const std::exception& e) {
        showValidationMessage(QString("Error: %1").arg(e.what()), true);
        animateError();
    }
}

void PatientRegistrationDialog::onSymptomSeverityChanged()
{
    validateForm();
}

void PatientRegistrationDialog::onPatientDataChanged()
{
    validateForm();
}

void PatientRegistrationDialog::onSymptomTextChanged()
{
    // Could implement auto-completion here
    validateForm();
}

void PatientRegistrationDialog::showSymptomSuggestions()
{
    // Implementation for symptom suggestions
}

void PatientRegistrationDialog::resetForm()
{
    // Clear patient info
    m_nameLineEdit->clear();
    m_ageSpinBox->setValue(25);
    m_genderComboBox->setCurrentIndex(0);
    m_phoneLineEdit->clear();
    m_addressLineEdit->clear();
    m_emergencyContactLineEdit->clear();
    m_emergencyPhoneLineEdit->clear();
    
    // Clear symptoms
    clearAllSymptoms();
    
    // Reset validation
    m_validationLabel->setVisible(false);
    m_statusLabel->setText("Ready to register patient");
    
    validateForm();
    
    // Set focus to name field
    m_nameLineEdit->setFocus();
}

bool PatientRegistrationDialog::validateForm()
{
    m_isValid = true;
    QStringList errors;
    
    // Validate required fields
    if (m_nameLineEdit->text().trimmed().isEmpty()) {
        errors << "Name is required";
        m_isValid = false;
    }
    
    if (m_ageSpinBox->value() == 0) {
        errors << "Valid age is required";
        m_isValid = false;
    }
    
    if (m_genderComboBox->currentIndex() == 0) {
        errors << "Gender is required";
        m_isValid = false;
    }
    
    // Show validation message
    if (!errors.isEmpty()) {
        showValidationMessage(errors.join(", "), true);
    } else {
        m_validationLabel->setVisible(false);
    }
    
    // Enable/disable register button
    m_registerButton->setEnabled(m_isValid);
    
    return m_isValid;
}

Patient PatientRegistrationDialog::createPatientFromForm()
{
    int patientId = m_databaseManager->getNextPatientId();
    std::string name = m_nameLineEdit->text().trimmed().toStdString();
    int age = m_ageSpinBox->value();
    std::string gender = m_genderComboBox->currentText().toStdString();
    
    Patient patient(patientId, name, age, gender);
    
    // Add symptoms
    for (SymptomWidget *widget : m_symptomWidgets) {
        patient.addSymptom(widget->getSymptom().toStdString(), widget->getSeverity());
    }
    
    return patient;
}

void PatientRegistrationDialog::updateSeverityLabel(int value)
{
    m_severityValueLabel->setText(QString::number(value));
    
    // Color code severity
    QString color;
    if (value >= 8) {
        color = "#d32f2f"; // Red
    } else if (value >= 6) {
        color = "#f57c00"; // Orange
    } else if (value >= 4) {
        color = "#fbc02d"; // Yellow
    } else {
        color = "#388e3c"; // Green
    }
    
    m_severityValueLabel->setStyleSheet(QString("QLabel { color: %1; font-weight: bold; }").arg(color));
}

void PatientRegistrationDialog::showValidationMessage(const QString& message, bool isError)
{
    m_validationLabel->setText(message);
    m_validationLabel->setVisible(true);
    
    if (isError) {
        m_validationLabel->setProperty("class", "critical");
    } else {
        m_validationLabel->setProperty("class", "subtitle");
    }
    
    // Auto-hide after 5 seconds if it's not an error
    if (!isError) {
        QTimer::singleShot(5000, this, [this]() {
            m_validationLabel->setVisible(false);
        });
    }
}

void PatientRegistrationDialog::animateSuccess()
{
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(1000);
    animation->setStartValue(1.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    
    // Could add more sophisticated success animation here
}

void PatientRegistrationDialog::animateError()
{
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(200);
    animation->setStartValue(1.0);
    animation->setEndValue(0.8);
    animation->setLoopCount(3); // Flash 3 times
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void PatientRegistrationDialog::addSymptomToList(const QString& symptom, int severity)
{
    SymptomWidget *widget = new SymptomWidget(symptom, severity);
    connect(widget, &SymptomWidget::removeRequested, this, &PatientRegistrationDialog::removeSymptom);
    connect(widget, &SymptomWidget::severityChanged, this, &PatientRegistrationDialog::onSymptomSeverityChanged);
    
    m_symptomWidgets.append(widget);
    updateSymptomList();
}

void PatientRegistrationDialog::removeSymptomFromList(SymptomWidget* widget)
{
    m_symptomWidgets.removeOne(widget);
    widget->deleteLater();
    updateSymptomList();
    m_statusLabel->setText("Symptom removed");
    validateForm();
}

void PatientRegistrationDialog::updateSymptomList()
{
    // Clear existing widgets from layout
    while (QLayoutItem *item = m_symptomsListLayout->takeAt(0)) {
        if (item->widget()) {
            item->widget()->setParent(nullptr);
        }
        delete item;
    }
    
    // Add symptom widgets
    for (SymptomWidget *widget : m_symptomWidgets) {
        m_symptomsListLayout->addWidget(widget);
    }
    
    // Add stretch at bottom
    m_symptomsListLayout->addStretch();
    
    // Show/hide clear button
    m_clearSymptomsButton->setVisible(!m_symptomWidgets.isEmpty());
}

QStringList PatientRegistrationDialog::getSymptomSuggestions(const QString& partialText)
{
    // Common symptoms for auto-completion
    static const QStringList commonSymptoms = {
        "chest pain", "headache", "fever", "cough", "shortness of breath",
        "dizziness", "nausea", "vomiting", "abdominal pain", "back pain",
        "fatigue", "weakness", "numbness", "tingling", "vision problems",
        "difficulty speaking", "confusion", "loss of consciousness"
    };
    
    QStringList suggestions;
    QString lowerPartial = partialText.toLower();
    
    for (const QString &symptom : commonSymptoms) {
        if (symptom.contains(lowerPartial)) {
            suggestions << symptom;
        }
    }
    
    return suggestions;
}
