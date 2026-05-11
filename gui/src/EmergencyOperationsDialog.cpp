#include "../include/EmergencyOperationsDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtCore/QDateTime>
#include <QtCore/QTimer>

using namespace std;

EmergencyOperationsDialog::EmergencyOperationsDialog(DatabaseManager* dbManager, EmergencySorter* sorter, QWidget *parent)
    : QDialog(parent)
    , m_mainLayout(nullptr)
    , m_operationsLayout(nullptr)
    , m_buttonLayout(nullptr)
    , m_systemStatusLabel(nullptr)
    , m_currentLoadLabel(nullptr)
    , m_queueSizeLabel(nullptr)
    , m_systemLoadBar(nullptr)
    , m_logArea(nullptr)
    , m_codeBlueButton(nullptr)
    , m_massCasualtyButton(nullptr)
    , m_optimizeButton(nullptr)
    , m_topPriorityButton(nullptr)
    , m_refreshButton(nullptr)
    , m_patientCountSpinBox(nullptr)
    , m_databaseManager(dbManager)
    , m_emergencySorter(sorter)
    , m_isProcessing(false)
{
    setupUI();
    setWindowTitle("Emergency Operations");
    setModal(true);
    resize(800, 600);
}

EmergencyOperationsDialog::~EmergencyOperationsDialog() {
}

void EmergencyOperationsDialog::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    
    // Status group
    QGroupBox* statusGroup = new QGroupBox("System Status", this);
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    
    m_systemStatusLabel = new QLabel("System Operational", this);
    m_systemStatusLabel->setStyleSheet("font-weight: bold; color: #27ae60; font-size: 16px; padding: 10px;");
    statusLayout->addWidget(m_systemStatusLabel);
    
    m_currentLoadLabel = new QLabel("Current Load: Normal", this);
    m_currentLoadLabel->setStyleSheet("color: #2c3e50; font-size: 14px; padding: 5px;");
    statusLayout->addWidget(m_currentLoadLabel);
    
    m_queueSizeLabel = new QLabel("Queue Size: 0 patients", this);
    m_queueSizeLabel->setStyleSheet("color: #34495e; font-size: 14px; padding: 5px;");
    statusLayout->addWidget(m_queueSizeLabel);
    
    m_systemLoadBar = new QProgressBar(this);
    m_systemLoadBar->setRange(0, 100);
    m_systemLoadBar->setValue(25);
    m_systemLoadBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #3498db; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    statusLayout->addWidget(m_systemLoadBar);
    
    m_mainLayout->addWidget(statusGroup);
    
    // Operations group
    QGroupBox* operationsGroup = new QGroupBox("Emergency Operations", this);
    m_operationsLayout = new QGridLayout(operationsGroup);
    
    // Code Blue button
    m_codeBlueButton = new QPushButton("CODE BLUE", this);
    m_codeBlueButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #e74c3c;"
        "  color: white;"
        "  border: none;"
        "  padding: 15px 20px;"
        "  border-radius: 8px;"
        "  font-weight: bold;"
        "  font-size: 16px;"
        "}"
        "QPushButton:hover { background-color: #c0392b; }"
        "QPushButton:pressed { background-color: #a93226; }"
    );
    connect(m_codeBlueButton, &QPushButton::clicked, this, &EmergencyOperationsDialog::onCodeBlueClicked);
    m_operationsLayout->addWidget(m_codeBlueButton, 0, 0, 2, 1);
    
    // Mass Casualty button
    QVBoxLayout* massCasualtyLayout = new QVBoxLayout();
    QLabel* massCasualtyLabel = new QLabel("Expected Patients:", this);
    massCasualtyLayout->addWidget(massCasualtyLabel);
    
    m_patientCountSpinBox = new QSpinBox(this);
    m_patientCountSpinBox->setRange(1, 100);
    m_patientCountSpinBox->setValue(10);
    m_patientCountSpinBox->setStyleSheet(
        "QSpinBox {"
        "  border: 2px solid #bdc3c7;"
        "  border-radius: 4px;"
        "  padding: 5px;"
        "  font-size: 14px;"
        "}"
    );
    massCasualtyLayout->addWidget(m_patientCountSpinBox);
    
    m_massCasualtyButton = new QPushButton("MASS CASUALTY", this);
    m_massCasualtyButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #f39c12;"
        "  color: white;"
        "  border: none;"
        "  padding: 12px 20px;"
        "  border-radius: 8px;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover { background-color: #e67e22; }"
        "QPushButton:pressed { background-color: #d35400; }"
    );
    connect(m_massCasualtyButton, &QPushButton::clicked, this, &EmergencyOperationsDialog::onMassCasualtyClicked);
    massCasualtyLayout->addWidget(m_massCasualtyButton);
    
    m_operationsLayout->addLayout(massCasualtyLayout, 0, 1, 2, 1);
    
    // Optimize button
    m_optimizeButton = new QPushButton("OPTIMIZE LOAD", this);
    m_optimizeButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 12px 20px;"
        "  border-radius: 8px;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
        "QPushButton:pressed { background-color: #21618c; }"
    );
    connect(m_optimizeButton, &QPushButton::clicked, this, &EmergencyOperationsDialog::onOptimizeClicked);
    m_operationsLayout->addWidget(m_optimizeButton, 2, 0);
    
    // Top Priority button
    m_topPriorityButton = new QPushButton("VIEW TOP PRIORITY", this);
    m_topPriorityButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #9b59b6;"
        "  color: white;"
        "  border: none;"
        "  padding: 12px 20px;"
        "  border-radius: 8px;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover { background-color: #8e44ad; }"
        "QPushButton:pressed { background-color: #7d3c98; }"
    );
    connect(m_topPriorityButton, &QPushButton::clicked, this, &EmergencyOperationsDialog::onTopPriorityClicked);
    m_operationsLayout->addWidget(m_topPriorityButton, 2, 1);
    
    m_mainLayout->addWidget(operationsGroup);
    
    // Log area
    m_logArea = new QTextEdit(this);
    m_logArea->setMaximumHeight(150);
    m_logArea->setReadOnly(true);
    m_logArea->setStyleSheet(
        "QTextEdit {"
        "  background-color: #2c3e50;"
        "  color: #ecf0f1;"
        "  border: 1px solid #34495e;"
        "  border-radius: 4px;"
        "  padding: 10px;"
        "  font-family: 'Consolas', 'Monaco', monospace;"
        "  font-size: 12px;"
        "}"
    );
    m_mainLayout->addWidget(new QLabel("Operation Log:"));
    m_mainLayout->addWidget(m_logArea);
    
    // Bottom buttons
    m_buttonLayout = new QHBoxLayout();
    
    m_refreshButton = new QPushButton("Refresh Status", this);
    m_refreshButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #95a5a6;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #7f8c8d; }"
    );
    connect(m_refreshButton, &QPushButton::clicked, this, &EmergencyOperationsDialog::onRefreshClicked);
    m_buttonLayout->addWidget(m_refreshButton);
    
    m_buttonLayout->addStretch();
    
    QPushButton* closeButton = new QPushButton("Close", this);
    closeButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #34495e;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #2c3e50; }"
    );
    connect(closeButton, &QPushButton::clicked, this, &QDialog::reject);
    m_buttonLayout->addWidget(closeButton);
    
    m_mainLayout->addLayout(m_buttonLayout);
    
    // Initial status update
    updateStatus();
}

void EmergencyOperationsDialog::updateStatus() {
    if (!m_databaseManager) return;
    
    DatabaseStats stats = m_databaseManager->getStatistics();
    
    // Update status labels
    m_queueSizeLabel->setText(QString("Queue Size: %1 patients").arg(stats.totalPatients));
    
    // Calculate system load (simplified)
    int loadPercent = 0;
    if (stats.totalPatients > 0) {
        loadPercent = min(100, (stats.criticalPatients * 50 + stats.urgentPatients * 25) / stats.totalPatients);
    }
    
    m_systemLoadBar->setValue(loadPercent);
    
    if (loadPercent > 80) {
        m_currentLoadLabel->setText("Current Load: CRITICAL");
        m_currentLoadLabel->setStyleSheet("color: #e74c3c; font-size: 14px; font-weight: bold; padding: 5px;");
        m_systemStatusLabel->setText("SYSTEM UNDER STRESS");
        m_systemStatusLabel->setStyleSheet("font-weight: bold; color: #e74c3c; font-size: 16px; padding: 10px;");
    } else if (loadPercent > 60) {
        m_currentLoadLabel->setText("Current Load: HIGH");
        m_currentLoadLabel->setStyleSheet("color: #f39c12; font-size: 14px; font-weight: bold; padding: 5px;");
        m_systemStatusLabel->setText("System Busy");
        m_systemStatusLabel->setStyleSheet("font-weight: bold; color: #f39c12; font-size: 16px; padding: 10px;");
    } else if (loadPercent > 40) {
        m_currentLoadLabel->setText("Current Load: MODERATE");
        m_currentLoadLabel->setStyleSheet("color: #f1c40f; font-size: 14px; font-weight: bold; padding: 5px;");
        m_systemStatusLabel->setText("System Operational");
        m_systemStatusLabel->setStyleSheet("font-weight: bold; color: #f1c40f; font-size: 16px; padding: 10px;");
    } else {
        m_currentLoadLabel->setText("Current Load: NORMAL");
        m_currentLoadLabel->setStyleSheet("color: #27ae60; font-size: 14px; font-weight: bold; padding: 5px;");
        m_systemStatusLabel->setText("System Operational");
        m_systemStatusLabel->setStyleSheet("font-weight: bold; color: #27ae60; font-size: 16px; padding: 10px;");
    }
    
    // Log current status
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] Status updated - %2 patients in queue")
                    .arg(timestamp)
                    .arg(stats.totalPatients));
}

void EmergencyOperationsDialog::onCodeBlueClicked() {
    if (m_isProcessing) return;
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, 
        "Code Blue Confirmation", 
        "Activate CODE BLUE emergency protocol?\n\nThis will trigger immediate response for critical patients.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        handleCodeBlue();
    }
}

void EmergencyOperationsDialog::handleCodeBlue() {
    if (m_isProcessing) return;
    
    m_isProcessing = true;
    m_codeBlueButton->setEnabled(false);
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] 🚨 CODE BLUE ACTIVATED").arg(timestamp));
    m_logArea->append(QString("[%1] Alerting all medical staff...").arg(timestamp));
    
    // Simulate code blue handling
    QTimer::singleShot(2000, [this]() {
        if (m_emergencySorter) {
            m_emergencySorter->handleCodeBlue();
        }
        
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        m_logArea->append(QString("[%1] ✅ Code Blue response initiated").arg(timestamp));
        m_logArea->append(QString("[%1] Critical patients being prioritized").arg(timestamp));
        
        updateStatus();
        
        m_isProcessing = false;
        m_codeBlueButton->setEnabled(true);
    });
}

void EmergencyOperationsDialog::onMassCasualtyClicked() {
    if (m_isProcessing) return;
    
    int patientCount = m_patientCountSpinBox->value();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, 
        "Mass Casualty Confirmation", 
        QString("Initiate MASS CASUALTY protocol for %1 patients?\n\nThis will reorganize the entire triage system.").arg(patientCount),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        handleMassCasualty(patientCount);
    }
}

void EmergencyOperationsDialog::handleMassCasualty(int patientCount) {
    if (m_isProcessing) return;
    
    m_isProcessing = true;
    m_massCasualtyButton->setEnabled(false);
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] 🚑 MASS CASUALTY ACTIVATED - %1 patients").arg(timestamp).arg(patientCount));
    m_logArea->append(QString("[%1] Reorganizing triage system...").arg(timestamp));
    
    // Simulate mass casualty handling
    QTimer::singleShot(3000, [this, patientCount]() {
        if (m_emergencySorter) {
            m_emergencySorter->handleMassCasualty(patientCount);
        }
        
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        m_logArea->append(QString("[%1] ✅ Mass casualty protocol initiated").arg(timestamp));
        m_logArea->append(QString("[%1] Triage system reorganized for %1 patients").arg(timestamp).arg(patientCount));
        
        updateStatus();
        
        m_isProcessing = false;
        m_massCasualtyButton->setEnabled(true);
    });
}

void EmergencyOperationsDialog::onOptimizeClicked() {
    if (m_isProcessing) return;
    
    m_isProcessing = true;
    m_optimizeButton->setEnabled(false);
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] ⚙️ Load optimization initiated").arg(timestamp));
    
    // Simulate optimization
    QTimer::singleShot(1500, [this]() {
        if (m_emergencySorter) {
            m_emergencySorter->optimizeForCurrentLoad();
        }
        
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        m_logArea->append(QString("[%1] ✅ Load optimization completed").arg(timestamp));
        m_logArea->append(QString("[%1] Patient queue reorganized for efficiency").arg(timestamp));
        
        updateStatus();
        
        m_isProcessing = false;
        m_optimizeButton->setEnabled(true);
    });
}

void EmergencyOperationsDialog::onTopPriorityClicked() {
    displayTopPriorityPatients(5);
}

void EmergencyOperationsDialog::displayTopPriorityPatients(int count) {
    if (!m_emergencySorter) return;
    
    vector<Patient> topPatients = m_emergencySorter->getTopPriorityPatients(count);
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] 📋 Displaying top %1 priority patients").arg(timestamp).arg(count));
    
    if (topPatients.empty()) {
        m_logArea->append(QString("[%1] No patients in system").arg(timestamp));
    } else {
        for (size_t i = 0; i < topPatients.size(); ++i) {
            const Patient& patient = topPatients[i];
            m_logArea->append(QString("[%1] %1. ID:%1 - %1 [%1]")
                            .arg(timestamp)
                            .arg(i + 1)
                            .arg(patient.getPatientId())
                            .arg(QString::fromStdString(patient.getName()))
                            .arg(QString::fromStdString(patient.getTriageLevelString())));
        }
    }
}

void EmergencyOperationsDialog::onRefreshClicked() {
    updateStatus();
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logArea->append(QString("[%1] 🔄 Status refreshed").arg(timestamp));
}
