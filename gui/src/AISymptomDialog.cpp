#include "../include/AISymptomDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QScrollBar>
#include <QtGui/QPainter>
#include <QtGui/QPen>
#include <QtGui/QBrush>
#include <QtCore/QDateTime>
#include <QtCore/QTextStream>

using namespace std;
#include <algorithm>

// ChatWidget implementation
ChatWidget::ChatWidget(QWidget *parent)
    : QWidget(parent)
    , m_isTyping(false)
{
    setupUI();
}

void ChatWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setSpacing(8);
    m_layout->setContentsMargins(8, 8, 8, 8);
    
    // Chat display area
    m_chatDisplay = new QTextEdit();
    m_chatDisplay->setReadOnly(true);
    m_chatDisplay->setMaximumHeight(300);
    m_chatDisplay->setStyleSheet("QTextEdit { background: #f8f9fa; border: 1px solid #dee2e6; border-radius: 6px; }");
    m_layout->addWidget(m_chatDisplay);
    
    // Input area
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->setSpacing(8);
    
    m_inputLineEdit = new QLineEdit();
    m_inputLineEdit->setPlaceholderText("Type your symptoms or answers here...");
    m_inputLineEdit->setStyleSheet("QLineEdit { padding: 8px; border: 2px solid #e0e0e0; border-radius: 6px; }");
    inputLayout->addWidget(m_inputLineEdit);
    
    m_sendButton = new QPushButton("Send");
    m_sendButton->setProperty("class", "primary");
    m_sendButton->setMaximumWidth(80);
    inputLayout->addWidget(m_sendButton);
    
    m_layout->addLayout(inputLayout);
    
    // Connections
    connect(m_sendButton, &QPushButton::clicked, this, &ChatWidget::onSendMessage);
    connect(m_inputLineEdit, &QLineEdit::returnPressed, this, &ChatWidget::onSendMessage);
    
    // Welcome message
    addMessage("Hello! I'm your AI symptom assistant. Please describe your symptoms, and I'll help analyze them.", false);
}

void ChatWidget::addMessage(const QString& message, bool isUser)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString htmlMessage;
    
    if (isUser) {
        htmlMessage = QString("<div style='margin: 4px 0; padding: 8px; background: #e3f2fd; border-radius: 6px;'><strong style='color: #1976d2;'>You [%1]:</strong> %2</div>")
                     .arg(timestamp, message);
    } else {
        htmlMessage = QString("<div style='margin: 4px 0; padding: 8px; background: #f1f8e9; border-radius: 6px;'><strong style='color: #388e3c;'>AI Assistant [%1]:</strong> %2</div>")
                     .arg(timestamp, message);
    }
    
    m_chatDisplay->append(htmlMessage);
    scrollToBottom();
}

void ChatWidget::addTypingIndicator()
{
    if (!m_isTyping) {
        m_isTyping = true;
        m_chatDisplay->append("<div style='margin: 4px 0; padding: 8px; background: #fff3e0; border-radius: 6px;'><em style='color: #f57c00;'>AI Assistant is thinking...</em></div>");
        scrollToBottom();
    }
}

void ChatWidget::removeTypingIndicator()
{
    if (m_isTyping) {
        // Remove the last typing indicator
        QTextCursor cursor = m_chatDisplay->textCursor();
        cursor.movePosition(QTextCursor::End);
        cursor.select(QTextCursor::BlockUnderCursor);
        cursor.removeSelectedText();
        m_isTyping = false;
    }
}

void ChatWidget::clearChat()
{
    m_chatDisplay->clear();
    addMessage("Chat cleared. How can I help you today?", false);
}

void ChatWidget::onSendMessage()
{
    QString message = m_inputLineEdit->text().trimmed();
    if (!message.isEmpty()) {
        addMessage(message, true);
        m_inputLineEdit->clear();
        emit messageEntered(message);
    }
}

void ChatWidget::scrollToBottom()
{
    QScrollBar *scrollBar = m_chatDisplay->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

// SymptomAnalysisWidget implementation
SymptomAnalysisWidget::SymptomAnalysisWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void SymptomAnalysisWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setSpacing(8);
    m_layout->setContentsMargins(8, 8, 8, 8);
    
    QLabel *titleLabel = new QLabel("Symptom Analysis");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(titleLabel);
    
    m_symptomListWidget = new QListWidget();
    m_symptomListWidget->setMaximumHeight(200);
    m_layout->addWidget(m_symptomListWidget);
    
    m_summaryLabel = new QLabel("No symptoms analyzed yet");
    m_summaryLabel->setProperty("class", "subtitle");
    m_summaryLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_summaryLabel);
}

void SymptomAnalysisWidget::setSymptoms(const std::vector<std::string>& symptoms)
{
    clearAnalysis();
    
    for (const auto& symptom : symptoms) {
        addSymptom(QString::fromStdString(symptom), 75); // Default confidence
    }
    
    if (!symptoms.empty()) {
        m_summaryLabel->setText(QString("Analyzed %1 symptoms").arg(symptoms.size()));
    }
}

void SymptomAnalysisWidget::addSymptom(const QString& symptom, int confidence)
{
    QListWidgetItem *item = new QListWidgetItem(m_symptomListWidget);
    
    QString displayText = QString("%1 (Confidence: %2%)").arg(symptom).arg(confidence);
    item->setText(displayText);
    
    // Color code based on confidence
    QColor bgColor;
    if (confidence >= 80) {
        bgColor = QColor(232, 245, 233); // Light green
    } else if (confidence >= 60) {
        bgColor = QColor(255, 248, 225); // Light yellow
    } else {
        bgColor = QColor(255, 235, 238); // Light red
    }
    
    item->setBackground(bgColor);
}

void SymptomAnalysisWidget::clearAnalysis()
{
    m_symptomListWidget->clear();
    m_summaryLabel->setText("No symptoms analyzed yet");
}

// DiagnosisResultWidget implementation
DiagnosisResultWidget::DiagnosisResultWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void DiagnosisResultWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setSpacing(12);
    m_layout->setContentsMargins(12, 12, 12, 12);
    
    // Title
    QLabel *titleLabel = new QLabel("Diagnosis Results");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(titleLabel);
    
    // Primary condition
    QGroupBox *primaryGroup = new QGroupBox("Primary Condition");
    primaryGroup->setProperty("class", "card");
    QVBoxLayout *primaryLayout = new QVBoxLayout(primaryGroup);
    
    m_primaryConditionLabel = new QLabel("No diagnosis available");
    m_primaryConditionLabel->setProperty("class", "subtitle");
    m_primaryConditionLabel->setAlignment(Qt::AlignCenter);
    primaryLayout->addWidget(m_primaryConditionLabel);
    
    m_confidenceLabel = new QLabel("Confidence: 0%");
    m_confidenceLabel->setAlignment(Qt::AlignCenter);
    primaryLayout->addWidget(m_confidenceLabel);
    
    m_confidenceBar = new QProgressBar();
    m_confidenceBar->setRange(0, 100);
    m_confidenceBar->setValue(0);
    primaryLayout->addWidget(m_confidenceBar);
    
    m_layout->addWidget(primaryGroup);
    
    // Urgency and action
    QGroupBox *urgencyGroup = new QGroupBox("Assessment");
    urgencyGroup->setProperty("class", "card");
    QVBoxLayout *urgencyLayout = new QVBoxLayout(urgencyGroup);
    
    m_urgencyLabel = new QLabel("Urgency: Unknown");
    m_urgencyLabel->setAlignment(Qt::AlignCenter);
    urgencyLayout->addWidget(m_urgencyLabel);
    
    m_actionLabel = new QLabel("Recommended Action: None");
    m_actionLabel->setAlignment(Qt::AlignCenter);
    urgencyLayout->addWidget(m_actionLabel);
    
    m_layout->addWidget(urgencyGroup);
    
    // Secondary conditions
    QGroupBox *secondaryGroup = new QGroupBox("Secondary Conditions");
    secondaryGroup->setProperty("class", "card");
    QVBoxLayout *secondaryLayout = new QVBoxLayout(secondaryGroup);
    
    m_secondaryConditionsList = new QListWidget();
    m_secondaryConditionsList->setMaximumHeight(100);
    secondaryLayout->addWidget(m_secondaryConditionsList);
    
    m_layout->addWidget(secondaryGroup);
    
    m_layout->addStretch();
}

void DiagnosisResultWidget::setDiagnosisResult(const DiagnosticResult& result)
{
    m_result = result;
    updateDisplay();
}

void DiagnosisResultWidget::updateDisplay()
{
    // Primary condition
    m_primaryConditionLabel->setText(QString::fromStdString(m_result.primaryCondition));
    
    // Confidence
    double confidence = m_result.confidenceScore * 100;
    m_confidenceLabel->setText(QString("Confidence: %1%").arg(confidence, 0, 'f', 1));
    m_confidenceBar->setValue(static_cast<int>(confidence));
    
    // Urgency
    QString urgency = QString::fromStdString(m_result.urgencyLevel);
    QString urgencyColor = getUrgencyColor(urgency);
    m_urgencyLabel->setText(QString("Urgency: %1").arg(urgency));
    m_urgencyLabel->setStyleSheet(QString("QLabel { color: %1; font-weight: bold; }").arg(urgencyColor));
    
    // Recommended action
    m_actionLabel->setText(QString("Recommended Action: %1").arg(QString::fromStdString(m_result.recommendedAction)));
    
    // Secondary conditions
    m_secondaryConditionsList->clear();
    for (const auto& condition : m_result.secondaryConditions) {
        m_secondaryConditionsList->addItem(QString::fromStdString(condition));
    }
}

void DiagnosisResultWidget::clearResults()
{
    m_primaryConditionLabel->setText("No diagnosis available");
    m_confidenceLabel->setText("Confidence: 0%");
    m_confidenceBar->setValue(0);
    m_urgencyLabel->setText("Urgency: Unknown");
    m_actionLabel->setText("Recommended Action: None");
    m_secondaryConditionsList->clear();
}

QString DiagnosisResultWidget::getUrgencyColor(const QString& urgency)
{
    if (urgency.toLower() == "critical") {
        return "#d32f2f";
    } else if (urgency.toLower() == "urgent") {
        return "#f57c00";
    } else if (urgency.toLower() == "delayed") {
        return "#fbc02d";
    } else {
        return "#388e3c";
    }
}

// AISymptomDialog implementation
AISymptomDialog::AISymptomDialog(AISymptomAnalyzer* analyzer, DatabaseManager* dbManager, QWidget *parent)
    : QDialog(parent)
    , m_aiAnalyzer(analyzer)
    , m_databaseManager(dbManager)
    , m_hardwareDevice(new HardwareDevice())
    , m_selectedPatientId(-1)
    , m_isAnalyzing(false)
    , m_hasVitalSigns(false)
    , m_currentVitals{0, 0, 0, 0, time(nullptr)}
{
    setupUI();
    setupConnections();
    applyStyleSheet();
    
    loadPatientList();
    resetForm();
}

AISymptomDialog::~AISymptomDialog()
{
    delete m_hardwareDevice;
}

void AISymptomDialog::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(12);
    m_mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // Title
    QLabel *titleLabel = new QLabel("AI Symptom Analysis");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(titleLabel);
    
    setupPatientSelectionGroup();
    m_mainLayout->addWidget(m_patientSelectionGroupBox);
    
    setupChatInterface();
    m_mainLayout->addWidget(m_chatGroupBox);
    
    setupSymptomInputGroup();
    m_mainLayout->addWidget(m_symptomInputGroupBox);
    
    setupVitalSignsGroup();
    m_mainLayout->addWidget(m_vitalSignsGroupBox);
    
    setupAnalysisGroup();
    m_mainLayout->addWidget(m_analysisGroupBox);
    
    setupControlGroup();
    m_mainLayout->addLayout(m_controlLayout);
    
    setWindowTitle("AI Symptom Analysis");
    setWindowIcon(QIcon(":/icons/ai.png"));
    setModal(true);
    resize(900, 800);
    setMinimumSize(700, 600);
}

void AISymptomDialog::setupPatientSelectionGroup()
{
    m_patientSelectionGroupBox = new QGroupBox("Patient Selection");
    m_patientSelectionGroupBox->setProperty("class", "card");
    
    QHBoxLayout *patientLayout = new QHBoxLayout(m_patientSelectionGroupBox);
    patientLayout->setSpacing(8);
    patientLayout->setContentsMargins(12, 12, 12, 12);
    
    patientLayout->addWidget(new QLabel("Select Patient:"));
    
    m_patientComboBox = new QComboBox();
    patientLayout->addWidget(m_patientComboBox);
    
    m_searchPatientButton = new QPushButton("Search");
    m_searchPatientButton->setProperty("class", "secondary");
    patientLayout->addWidget(m_searchPatientButton);
    
    patientLayout->addStretch();
    
    m_selectedPatientLabel = new QLabel("No patient selected");
    m_selectedPatientLabel->setProperty("class", "subtitle");
    patientLayout->addWidget(m_selectedPatientLabel);
}

void AISymptomDialog::setupSymptomInputGroup()
{
    m_symptomInputGroupBox = new QGroupBox("Symptom Input");
    m_symptomInputGroupBox->setProperty("class", "card");
    
    QVBoxLayout *symptomLayout = new QVBoxLayout(m_symptomInputGroupBox);
    symptomLayout->setSpacing(8);
    symptomLayout->setContentsMargins(12, 12, 12, 12);
    
    // Quick symptom input
    QHBoxLayout *quickLayout = new QHBoxLayout();
    m_quickSymptomLineEdit = new QLineEdit();
    m_quickSymptomLineEdit->setPlaceholderText("Enter a symptom (e.g., chest pain, headache)");
    quickLayout->addWidget(m_quickSymptomLineEdit);
    
    m_addSymptomButton = new QPushButton("Add");
    m_addSymptomButton->setProperty("class", "secondary");
    quickLayout->addWidget(m_addSymptomButton);
    
    symptomLayout->addLayout(quickLayout);
    
    // Detailed symptom input
    QLabel *detailLabel = new QLabel("Or describe your symptoms in detail:");
    symptomLayout->addWidget(detailLabel);
    
    m_symptomTextEdit = new QTextEdit();
    m_symptomTextEdit->setMaximumHeight(100);
    m_symptomTextEdit->setPlaceholderText("Please describe all your symptoms, including when they started, severity, and any triggers...");
    symptomLayout->addWidget(m_symptomTextEdit);
    
    // Symptom list
    symptomLayout->addWidget(new QLabel("Current Symptoms:"));
    m_symptomListWidget = new QListWidget();
    m_symptomListWidget->setMaximumHeight(120);
    symptomLayout->addWidget(m_symptomListWidget);
    
    m_clearSymptomsButton = new QPushButton("Clear All Symptoms");
    m_clearSymptomsButton->setProperty("class", "secondary");
    symptomLayout->addWidget(m_clearSymptomsButton);
}

void AISymptomDialog::setupChatInterface()
{
    m_chatGroupBox = new QGroupBox("AI Assistant Chat");
    m_chatGroupBox->setProperty("class", "card");
    
    QVBoxLayout *chatLayout = new QVBoxLayout(m_chatGroupBox);
    chatLayout->setSpacing(8);
    chatLayout->setContentsMargins(12, 12, 12, 12);
    
    m_chatWidget = new ChatWidget();
    chatLayout->addWidget(m_chatWidget);
}

void AISymptomDialog::setupVitalSignsGroup()
{
    m_vitalSignsGroupBox = new QGroupBox("Vital Signs");
    m_vitalSignsGroupBox->setProperty("class", "card");
    
    QVBoxLayout *vitalsLayout = new QVBoxLayout(m_vitalSignsGroupBox);
    vitalsLayout->setSpacing(8);
    vitalsLayout->setContentsMargins(12, 12, 12, 12);
    
    // Current vital signs display
    QHBoxLayout *vitalsDisplayLayout = new QHBoxLayout();
    
    m_bpLabel = new QLabel("BP: --/-- mmHg");
    vitalsDisplayLayout->addWidget(m_bpLabel);
    
    m_oxygenLabel = new QLabel("SpO2: --%");
    vitalsDisplayLayout->addWidget(m_oxygenLabel);
    
    m_temperatureLabel = new QLabel("Temp: --°C");
    vitalsDisplayLayout->addWidget(m_temperatureLabel);
    
    vitalsDisplayLayout->addStretch();
    
    vitalsLayout->addLayout(vitalsDisplayLayout);
    
    // Vital signs input
    QHBoxLayout *vitalsInputLayout = new QHBoxLayout();
    
    m_measureVitalsButton = new QPushButton("Measure Vitals");
    m_measureVitalsButton->setProperty("class", "primary");
    vitalsInputLayout->addWidget(m_measureVitalsButton);
    
    m_enterVitalsButton = new QPushButton("Enter Manually");
    m_enterVitalsButton->setProperty("class", "secondary");
    vitalsInputLayout->addWidget(m_enterVitalsButton);
    
    vitalsInputLayout->addStretch();
    
    vitalsLayout->addLayout(vitalsInputLayout);
}

void AISymptomDialog::setupAnalysisGroup()
{
    m_analysisGroupBox = new QGroupBox("Analysis Results");
    m_analysisGroupBox->setProperty("class", "card");
    
    QVBoxLayout *analysisLayout = new QVBoxLayout(m_analysisGroupBox);
    analysisLayout->setSpacing(12);
    analysisLayout->setContentsMargins(12, 12, 12, 12);
    
    // Progress
    m_analysisProgressBar = new QProgressBar();
    m_analysisProgressBar->setRange(0, 100);
    m_analysisProgressBar->setValue(0);
    analysisLayout->addWidget(m_analysisProgressBar);
    
    m_analysisStatusLabel = new QLabel("Ready to analyze");
    m_analysisStatusLabel->setAlignment(Qt::AlignCenter);
    analysisLayout->addWidget(m_analysisStatusLabel);
    
    // Results widgets
    m_symptomAnalysisWidget = new SymptomAnalysisWidget();
    analysisLayout->addWidget(m_symptomAnalysisWidget);
    
    m_diagnosisResultWidget = new DiagnosisResultWidget();
    analysisLayout->addWidget(m_diagnosisResultWidget);
}

void AISymptomDialog::setupControlGroup()
{
    m_controlLayout = new QHBoxLayout();
    m_controlLayout->setSpacing(8);
    
    m_startAnalysisButton = new QPushButton("Start Analysis");
    m_startAnalysisButton->setProperty("class", "primary");
    m_startAnalysisButton->setEnabled(false);
    
    m_resetButton = new QPushButton("Reset");
    m_resetButton->setProperty("class", "secondary");
    
    m_saveDiagnosisButton = new QPushButton("Save Diagnosis");
    m_saveDiagnosisButton->setProperty("class", "primary");
    m_saveDiagnosisButton->setEnabled(false);
    
    m_exportReportButton = new QPushButton("Export Report");
    m_exportReportButton->setProperty("class", "secondary");
    m_exportReportButton->setEnabled(false);
    
    m_controlLayout->addWidget(m_startAnalysisButton);
    m_controlLayout->addWidget(m_resetButton);
    m_controlLayout->addWidget(m_saveDiagnosisButton);
    m_controlLayout->addWidget(m_exportReportButton);
    m_controlLayout->addStretch();
}

void AISymptomDialog::setupConnections()
{
    // Patient selection
    connect(m_patientComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AISymptomDialog::onPatientSelected);
    connect(m_searchPatientButton, &QPushButton::clicked, [this]() {
        // Could implement patient search dialog here
    });
    
    // Symptom input
    connect(m_quickSymptomLineEdit, &QLineEdit::returnPressed, this, &AISymptomDialog::onSymptomEntered);
    connect(m_addSymptomButton, &QPushButton::clicked, this, &AISymptomDialog::onSymptomEntered);
    connect(m_clearSymptomsButton, &QPushButton::clicked, this, &AISymptomDialog::clearSymptoms);
    
    // Chat interface
    connect(m_chatWidget, &ChatWidget::messageEntered, this, &AISymptomDialog::processUserInput);
    
    // Vital signs
    connect(m_measureVitalsButton, &QPushButton::clicked, [this]() {
        // Could integrate with vital signs dialog here
        m_hasVitalSigns = true;
        m_currentVitals = {120, 80, 98, 36.5, time(nullptr)}; // Mock data
        onVitalSignsUpdated();
    });
    
    connect(m_enterVitalsButton, &QPushButton::clicked, [this]() {
        // Could show vital signs input dialog here
        m_hasVitalSigns = true;
        m_currentVitals = {120, 80, 98, 36.5, time(nullptr)}; // Mock data
        onVitalSignsUpdated();
    });
    
    // Analysis controls
    connect(m_startAnalysisButton, &QPushButton::clicked, this, &AISymptomDialog::startAnalysis);
    connect(m_resetButton, &QPushButton::clicked, this, &AISymptomDialog::resetAnalysis);
    connect(m_saveDiagnosisButton, &QPushButton::clicked, this, &AISymptomDialog::saveDiagnosis);
    connect(m_exportReportButton, &QPushButton::clicked, this, &AISymptomDialog::exportReport);
    
    // Timers
    m_analysisTimer = new QTimer(this);
    connect(m_analysisTimer, &QTimer::timeout, this, &AISymptomDialog::onAnalysisComplete);
    
    m_typingTimer = new QTimer(this);
    connect(m_typingTimer, &QTimer::timeout, this, &AISymptomDialog::generateFollowUpQuestions);
}

void AISymptomDialog::applyStyleSheet()
{
    // Additional styling if needed
}

void AISymptomDialog::loadPatientList()
{
    m_patientComboBox->clear();
    m_patientComboBox->addItem("No Selection");
    
    std::vector<Patient> patients = m_databaseManager->loadAllPatients();
    for (const auto& patient : patients) {
        QString displayText = QString("%1 (ID: %2)")
                             .arg(QString::fromStdString(patient.getName()))
                             .arg(patient.getPatientId());
        m_patientComboBox->addItem(displayText, QVariant(patient.getPatientId()));
    }
}

void AISymptomDialog::onPatientSelected()
{
    int index = m_patientComboBox->currentIndex();
    if (index > 0) {
        QVariant patientData = m_patientComboBox->itemData(index);
        m_selectedPatientId = patientData.toInt();
        
        Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
        if (patient.getPatientId() != -1) {
            m_selectedPatientLabel->setText(QString("Selected: %1 (ID: %2)")
                                          .arg(QString::fromStdString(patient.getName()))
                                          .arg(patient.getPatientId()));
            
            // Load existing symptoms
            m_symptoms.clear();
            for (const auto& symptom : patient.getSymptoms()) {
                m_symptoms.push_back(symptom.description);
                addSymptom(QString::fromStdString(symptom.description));
            }
            
            // Load vital signs
            m_currentVitals = patient.getVitalSigns();
            m_hasVitalSigns = true;
            onVitalSignsUpdated();
            
            m_chatWidget->addMessage(QString("Loaded patient data for %1").arg(QString::fromStdString(patient.getName())), false);
        }
    } else {
        m_selectedPatientId = -1;
        m_selectedPatientLabel->setText("No patient selected");
        resetForm();
    }
}

void AISymptomDialog::onSymptomEntered()
{
    QString symptom = m_quickSymptomLineEdit->text().trimmed();
    if (!symptom.isEmpty()) {
        addSymptom(symptom);
        m_quickSymptomLineEdit->clear();
        m_chatWidget->addMessage(QString("Added symptom: %1").arg(symptom), true);
        validateInput();
    }
}

void AISymptomDialog::addSymptom(const QString& symptom)
{
    m_symptoms.push_back(symptom.toStdString());
    updateSymptomList();
    validateInput();
}

void AISymptomDialog::removeSymptom(int index)
{
    if (index >= 0 && index < m_symptoms.size()) {
        m_symptoms.erase(m_symptoms.begin() + index);
        updateSymptomList();
        validateInput();
    }
}

void AISymptomDialog::clearSymptoms()
{
    m_symptoms.clear();
    updateSymptomList();
    m_symptomTextEdit->clear();
    validateInput();
}

void AISymptomDialog::updateSymptomList()
{
    m_symptomListWidget->clear();
    for (const auto& symptom : m_symptoms) {
        m_symptomListWidget->addItem(QString::fromStdString(symptom));
    }
}

void AISymptomDialog::processUserInput()
{
    QString userInput = m_chatWidget->m_inputLineEdit->text().trimmed();
    if (!userInput.isEmpty()) {
        m_chatWidget->addMessage(userInput, true);
        
        // Process symptoms from user input
        QStringList words = userInput.split(' ', Qt::SkipEmptyParts);
        for (const QString& word : words) {
            if (word.length() > 3) { // Only consider words longer than 3 characters
                addSymptom(word);
            }
        }
        
        // Generate AI response
        QString response = generateAIResponse(userInput);
        m_chatWidget->addTypingIndicator();
        
        // Simulate AI thinking time
        QTimer::singleShot(1500, [this, response]() {
            m_chatWidget->removeTypingIndicator();
            m_chatWidget->addMessage(response, false);
            
            if (!m_symptoms.empty()) {
                generateFollowUpQuestions();
            }
        });
    }
}

QString AISymptomDialog::generateAIResponse(const QString& userMessage)
{
    QString response;
    
    if (userMessage.contains("pain") || userMessage.contains("ache")) {
        response = "I understand you're experiencing pain. Can you tell me more about the location, severity (1-10), and when it started?";
    } else if (userMessage.contains("fever") || userMessage.contains("temperature")) {
        response = "Fever noted. Do you have any other symptoms like chills, sweating, or body aches?";
    } else if (userMessage.contains("headache")) {
        response = "Headache recorded. Is it a sharp or dull pain? Have you had headaches before?";
    } else if (userMessage.contains("chest")) {
        response = "Chest symptoms require careful evaluation. Are you also experiencing shortness of breath, dizziness, or pain radiating to your arm or jaw?";
    } else if (userMessage.contains("breath") || userMessage.contains("breathing")) {
        response = "Breathing difficulties noted. Are you having trouble catching your breath, or do you feel like you can't get enough air?";
    } else {
        response = "Thank you for that information. Can you tell me more about your symptoms, such as when they started and what makes them better or worse?";
    }
    
    return response;
}

void AISymptomDialog::generateFollowUpQuestions()
{
    if (m_symptoms.size() > 0 && m_symptoms.size() < 5) {
        QStringList questions;
        questions << "When did these symptoms start?"
                  << "Have you had similar symptoms before?"
                  << "What makes the symptoms better or worse?"
                  << "Are you taking any medications?"
                  << "Do you have any existing medical conditions?";
        
        QString question = questions[m_symptoms.size() - 1];
        askFollowUpQuestion(question);
    }
}

void AISymptomDialog::askFollowUpQuestion(const QString& question)
{
    m_chatWidget->addMessage(question, false);
}

void AISymptomDialog::onVitalSignsUpdated()
{
    m_bpLabel->setText(QString("BP: %1/%2 mmHg")
                     .arg(m_currentVitals.bloodPressureSystolic)
                     .arg(m_currentVitals.bloodPressureDiastolic));
    m_oxygenLabel->setText(QString("SpO2: %1%").arg(m_currentVitals.oxygenLevel));
    m_temperatureLabel->setText(QString("Temp: %1°C").arg(m_currentVitals.temperature));
    
    m_chatWidget->addMessage(QString("Vital signs updated: BP %1/%2, SpO2 %3%, Temp %4°C")
                            .arg(m_currentVitals.bloodPressureSystolic)
                            .arg(m_currentVitals.bloodPressureDiastolic)
                            .arg(m_currentVitals.oxygenLevel)
                            .arg(m_currentVitals.temperature), false);
    
    validateInput();
}

void AISymptomDialog::startAnalysis()
{
    if (!validateInput()) {
        return;
    }
    
    m_isAnalyzing = true;
    enableControls(false);
    showThinkingAnimation(true);
    
    m_analysisStatusLabel->setText("Analyzing symptoms...");
    updateAnalysisProgress(0);
    
    // Process detailed symptoms from text input
    QString detailedSymptoms = m_symptomTextEdit->toPlainText().trimmed();
    if (!detailedSymptoms.isEmpty()) {
        QStringList words = detailedSymptoms.split(' ', Qt::SkipEmptyParts);
        for (const QString& word : words) {
            if (word.length() > 3) {
                m_symptoms.push_back(word.toStdString());
            }
        }
    }
    
    // Start analysis animation
    animateProgress();
    
    // Simulate analysis time
    m_analysisTimer->start(3000); // 3 seconds analysis
}

void AISymptomDialog::onAnalysisComplete()
{
    m_analysisTimer->stop();
    
    try {
        // Convert symptoms to vector of strings for AI analyzer
        std::vector<std::string> symptomStrings;
        for (const auto& symptom : m_symptoms) {
            symptomStrings.push_back(symptom);
        }
        
        // Perform AI analysis
        m_currentDiagnosis = m_aiAnalyzer->analyzeSymptoms(symptomStrings, m_currentVitals);
        
        // Display results
        displayResults();
        
        m_analysisStatusLabel->setText("Analysis complete");
        updateAnalysisProgress(100);
        
        enableControls(true);
        showThinkingAnimation(false);
        animateDiagnosisComplete();
        
    } catch (const std::exception& e) {
        m_analysisStatusLabel->setText(QString("Analysis failed: %1").arg(e.what()));
        enableControls(true);
        showThinkingAnimation(false);
    }
}

void AISymptomDialog::displayResults()
{
    // Update symptom analysis widget
    m_symptomAnalysisWidget->setSymptoms(m_symptoms);
    
    // Update diagnosis result widget
    m_diagnosisResultWidget->setDiagnosisResult(m_currentDiagnosis);
    
    // Show results in chat
    m_chatWidget->addMessage("Analysis complete! Here are the results:", false);
    m_chatWidget->addMessage(QString("Primary condition: %1").arg(QString::fromStdString(m_currentDiagnosis.primaryCondition)), false);
    m_chatWidget->addMessage(QString("Confidence: %1%").arg(m_currentDiagnosis.confidenceScore * 100, 0, 'f', 1), false);
    m_chatWidget->addMessage(QString("Urgency: %1").arg(QString::fromStdString(m_currentDiagnosis.urgencyLevel)), false);
    m_chatWidget->addMessage(QString("Recommended action: %1").arg(QString::fromStdString(m_currentDiagnosis.recommendedAction)), false);
}

void AISymptomDialog::saveDiagnosis()
{
    if (m_selectedPatientId == -1) {
        QMessageBox::warning(this, "Warning", "Please select a patient first");
        return;
    }
    
    try {
        Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
        if (patient.getPatientId() != -1) {
            patient.setAIDiagnosis(m_currentDiagnosis.primaryCondition);
            
            if (m_databaseManager->updatePatient(patient)) {
                QMessageBox::information(this, "Success", "Diagnosis saved successfully!");
                m_chatWidget->addMessage("Diagnosis saved to patient record", false);
            } else {
                QMessageBox::warning(this, "Error", "Failed to save diagnosis");
            }
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", QString("Failed to save diagnosis: %1").arg(e.what()));
    }
}

void AISymptomDialog::exportReport()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Export AI Analysis Report",
                                                   QString("ai_analysis_%1.txt").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
                                                   "Text Files (*.txt)");
    
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            stream << "AI Symptom Analysis Report\n";
            stream << "==========================\n\n";
            stream << "Generated: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n\n";
            
            if (m_selectedPatientId != -1) {
                Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
                stream << "Patient: " << QString::fromStdString(patient.getName()) << " (ID: " << patient.getPatientId() << ")\n\n";
            }
            
            stream << "Symptoms:\n";
            for (const auto& symptom : m_symptoms) {
                stream << "- " << QString::fromStdString(symptom) << "\n";
            }
            
            stream << "\nVital Signs:\n";
            stream << "Blood Pressure: " << m_currentVitals.bloodPressureSystolic << "/" << m_currentVitals.bloodPressureDiastolic << " mmHg\n";
            stream << "Oxygen Level: " << m_currentVitals.oxygenLevel << "%\n";
            stream << "Temperature: " << m_currentVitals.temperature << "°C\n\n";
            
            stream << "Analysis Results:\n";
            stream << "Primary Condition: " << QString::fromStdString(m_currentDiagnosis.primaryCondition) << "\n";
            stream << "Confidence: " << (m_currentDiagnosis.confidenceScore * 100) << "%\n";
            stream << "Urgency: " << QString::fromStdString(m_currentDiagnosis.urgencyLevel) << "\n";
            stream << "Recommended Action: " << QString::fromStdString(m_currentDiagnosis.recommendedAction) << "\n";
            
            if (!m_currentDiagnosis.secondaryConditions.empty()) {
                stream << "\nSecondary Conditions:\n";
                for (const auto& condition : m_currentDiagnosis.secondaryConditions) {
                    stream << "- " << QString::fromStdString(condition) << "\n";
                }
            }
            
            file.close();
            
            QMessageBox::information(this, "Export Complete", "AI analysis report exported successfully!");
        } else {
            QMessageBox::warning(this, "Export Failed", "Failed to export report");
        }
    }
}

void AISymptomDialog::resetAnalysis()
{
    resetForm();
    m_chatWidget->clearChat();
    m_symptomAnalysisWidget->clearAnalysis();
    m_diagnosisResultWidget->clearResults();
}

bool AISymptomDialog::validateInput()
{
    bool hasSymptoms = !m_symptoms.empty() || !m_symptomTextEdit->toPlainText().trimmed().isEmpty();
    m_startAnalysisButton->setEnabled(hasSymptoms);
    return hasSymptoms;
}

void AISymptomDialog::resetForm()
{
    m_selectedPatientId = -1;
    m_selectedPatientLabel->setText("No patient selected");
    m_patientComboBox->setCurrentIndex(0);
    
    m_symptoms.clear();
    updateSymptomList();
    m_symptomTextEdit->clear();
    m_quickSymptomLineEdit->clear();
    
    m_hasVitalSigns = false;
    m_currentVitals = {0, 0, 0, 0, time(nullptr)};
    onVitalSignsUpdated();
    
    m_isAnalyzing = false;
    enableControls(true);
    showThinkingAnimation(false);
    
    m_analysisProgressBar->setValue(0);
    m_analysisStatusLabel->setText("Ready to analyze");
    
    m_saveDiagnosisButton->setEnabled(false);
    m_exportReportButton->setEnabled(false);
}

void AISymptomDialog::enableControls(bool enabled)
{
    m_startAnalysisButton->setEnabled(enabled && !m_symptoms.empty());
    m_resetButton->setEnabled(enabled);
    m_patientComboBox->setEnabled(enabled);
    m_symptomTextEdit->setEnabled(enabled);
    m_quickSymptomLineEdit->setEnabled(enabled);
    m_addSymptomButton->setEnabled(enabled);
    m_clearSymptomsButton->setEnabled(enabled);
    m_measureVitalsButton->setEnabled(enabled);
    m_enterVitalsButton->setEnabled(enabled);
}

void AISymptomDialog::showThinkingAnimation(bool show)
{
    if (show) {
        animateThinking();
    } else {
        // Stop thinking animation
        if (m_thinkingAnimation) {
            m_thinkingAnimation->stop();
        }
    }
}

void AISymptomDialog::animateThinking()
{
    m_thinkingAnimation = new QPropertyAnimation(this, "windowOpacity");
    m_thinkingAnimation->setDuration(1000);
    m_thinkingAnimation->setStartValue(1.0);
    m_thinkingAnimation->setEndValue(0.9);
    m_thinkingAnimation->setLoopCount(-1); // Infinite loop
    m_thinkingAnimation->start(QAbstractAnimation::DeleteWhenStopped);
}

void AISymptomDialog::animateDiagnosisComplete()
{
    // Create a completion animation
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(500);
    animation->setStartValue(1.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void AISymptomDialog::animateProgress()
{
    m_progressAnimation = new QParallelAnimationGroup();
    
    // Animate progress bar
    QPropertyAnimation *progressAnim = new QPropertyAnimation(m_analysisProgressBar, "value");
    progressAnim->setDuration(3000);
    progressAnim->setStartValue(0);
    progressAnim->setEndValue(100);
    m_progressAnimation->addAnimation(progressAnim);
    
    // Animate status label
    QPropertyAnimation *statusAnim = new QPropertyAnimation(m_analysisStatusLabel, "geometry");
    statusAnim->setDuration(3000);
    statusAnim->setStartValue(m_analysisStatusLabel->geometry());
    statusAnim->setEndValue(m_analysisStatusLabel->geometry().adjusted(0, -5, 0, 5));
    statusAnim->setLoopCount(3);
    m_progressAnimation->addAnimation(statusAnim);
    
    m_progressAnimation->start(QAbstractAnimation::DeleteWhenStopped);
}

void AISymptomDialog::updateAnalysisProgress(int progress)
{
    m_analysisProgressBar->setValue(progress);
}
