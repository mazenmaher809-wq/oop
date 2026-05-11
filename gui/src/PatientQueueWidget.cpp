#include "../include/PatientQueueWidget.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QHeaderView>
#include <QtCore/QDateTime>

using namespace std;

PatientQueueWidget::PatientQueueWidget(QWidget *parent)
    : QWidget(parent)
    , m_mainLayout(nullptr)
    , m_queueTable(nullptr)
    , m_statisticsLabel(nullptr)
    , m_refreshButton(nullptr)
    , m_loadingBar(nullptr)
    , m_updateTimer(nullptr)
    , m_databaseManager(nullptr)
    , m_isLoading(false)
{
    setupUI();
}

PatientQueueWidget::~PatientQueueWidget() {
    if (m_updateTimer) {
        m_updateTimer->stop();
        delete m_updateTimer;
    }
}

void PatientQueueWidget::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    
    // Header with statistics
    m_statisticsLabel = new QLabel("Loading patient queue...", this);
    m_statisticsLabel->setStyleSheet("font-weight: bold; color: #2c3e50; padding: 10px;");
    m_statisticsLabel->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(m_statisticsLabel);
    
    // Loading bar
    m_loadingBar = new QProgressBar(this);
    m_loadingBar->setVisible(false);
    m_loadingBar->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; }");
    m_mainLayout->addWidget(m_loadingBar);
    
    // Queue table
    m_queueTable = new QTableWidget(this);
    m_queueTable->setColumnCount(7);
    m_queueTable->setHorizontalHeaderLabels({"ID", "Name", "Age", "Triage", "Priority", "Waiting Time", "Status"});
    m_queueTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_queueTable->setAlternatingRowColors(true);
    m_queueTable->horizontalHeader()->setStretchLastSection(true);
    
    // Style the table
    m_queueTable->setStyleSheet(
        "QTableWidget {"
        "  gridline-color: #d0d0d0;"
        "  background-color: white;"
        "  alternate-background-color: #f8f9fa;"
        "}"
        "QTableWidget::item {"
        "  padding: 8px;"
        "  border: none;"
        "}"
        "QHeaderView::section {"
        "  background-color: #3498db;"
        "  color: white;"
        "  padding: 8px;"
        "  font-weight: bold;"
        "}"
    );
    
    connect(m_queueTable, &QTableWidget::cellClicked, this, &PatientQueueWidget::onPatientSelected);
    m_mainLayout->addWidget(m_queueTable);
    
    // Refresh button
    m_refreshButton = new QPushButton("Refresh Queue", this);
    m_refreshButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 10px 20px;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
        "QPushButton:pressed { background-color: #21618c; }"
    );
    connect(m_refreshButton, &QPushButton::clicked, this, &PatientQueueWidget::onRefreshClicked);
    m_mainLayout->addWidget(m_refreshButton);
    
    // Auto-update timer
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &PatientQueueWidget::onUpdateTimer);
    m_updateTimer->start(30000); // Update every 30 seconds
}

void PatientQueueWidget::setDatabaseManager(DatabaseManager* dbManager) {
    m_databaseManager = dbManager;
    refreshQueue();
}

void PatientQueueWidget::refreshQueue() {
    if (!m_databaseManager || m_isLoading) return;
    
    m_isLoading = true;
    m_loadingBar->setVisible(true);
    m_loadingBar->setRange(0, 0); // Indeterminate progress
    m_refreshButton->setEnabled(false);
    
    updateQueueDisplay();
    updateStatistics();
    
    m_isLoading = false;
    m_loadingBar->setVisible(false);
    m_refreshButton->setEnabled(true);
}

void PatientQueueWidget::updateQueueDisplay() {
    if (!m_databaseManager) return;
    
    vector<Patient> patients = m_databaseManager->loadAllPatients();
    
    // Sort patients by priority (highest first)
    sort(patients.begin(), patients.end(), [](const Patient& a, const Patient& b) {
        return a.getPriorityScore() > b.getPriorityScore();
    });
    
    m_queueTable->setRowCount(patients.size());
    
    for (size_t i = 0; i < patients.size(); ++i) {
        const Patient& patient = patients[i];
        
        // Calculate waiting time
        time_t now = time(nullptr);
        int waitingMinutes = static_cast<int>((now - patient.getArrivalTime()) / 60);
        QString waitingTime = QString("%1h %2m").arg(waitingMinutes / 60).arg(waitingMinutes % 60);
        
        // Set table items
        m_queueTable->setItem(i, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
        m_queueTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
        m_queueTable->setItem(i, 2, new QTableWidgetItem(QString::number(patient.getAge())));
        m_queueTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
        m_queueTable->setItem(i, 4, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
        m_queueTable->setItem(i, 5, new QTableWidgetItem(waitingTime));
        
        // Status based on triage level
        QString status;
        switch (patient.getTriageLevel()) {
            case TriageLevel::IMMEDIATE: status = "Critical"; break;
            case TriageLevel::URGENT: status = "Urgent"; break;
            case TriageLevel::DELAYED: status = "Delayed"; break;
            case TriageLevel::MINIMAL: status = "Minimal"; break;
        }
        m_queueTable->setItem(i, 6, new QTableWidgetItem(status));
        
        // Color code based on priority
        for (int col = 0; col < 7; ++col) {
            QTableWidgetItem* item = m_queueTable->item(i, col);
            if (item) {
                if (patient.getTriageLevel() == TriageLevel::IMMEDIATE) {
                    item->setBackground(QColor("#ffebee")); // Light red
                } else if (patient.getTriageLevel() == TriageLevel::URGENT) {
                    item->setBackground(QColor("#fff3e0")); // Light orange
                } else if (patient.getTriageLevel() == TriageLevel::DELAYED) {
                    item->setBackground(QColor("#fff9c4")); // Light yellow
                }
            }
        }
    }
    
    // Resize columns to content
    m_queueTable->resizeColumnsToContents();
}

void PatientQueueWidget::updateStatistics() {
    if (!m_databaseManager) return;
    
    DatabaseStats stats = m_databaseManager->getStatistics();
    QString statsText = QString(
        "Total Patients: %1 | Critical: %2 | Urgent: %3 | Delayed: %4 | Minimal: %5"
    ).arg(stats.totalPatients)
     .arg(stats.criticalPatients)
     .arg(stats.urgentPatients)
     .arg(stats.delayedPatients)
     .arg(stats.minimalPatients);
    
    m_statisticsLabel->setText(statsText);
}

void PatientQueueWidget::onRefreshClicked() {
    refreshQueue();
}

void PatientQueueWidget::onPatientSelected(int row, int column) {
    Q_UNUSED(column);
    
    if (row < 0 || row >= m_queueTable->rowCount()) return;
    
    int patientId = m_queueTable->item(row, 0)->text().toInt();
    
    QMessageBox::information(this, 
        "Patient Selected", 
        QString("Selected Patient ID: %1\nClick on patient details for more information.").arg(patientId));
}

void PatientQueueWidget::onUpdateTimer() {
    refreshQueue();
}
