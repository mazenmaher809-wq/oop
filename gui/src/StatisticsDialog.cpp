#include "../include/StatisticsDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QFileDialog>
#include <QtCore/QDateTime>

using namespace std;

StatisticsDialog::StatisticsDialog(DatabaseManager* dbManager, QWidget *parent)
    : QDialog(parent)
    , m_mainLayout(nullptr)
    , m_statsLayout(nullptr)
    , m_buttonLayout(nullptr)
    , m_totalPatientsLabel(nullptr)
    , m_criticalPatientsLabel(nullptr)
    , m_urgentPatientsLabel(nullptr)
    , m_delayedPatientsLabel(nullptr)
    , m_minimalPatientsLabel(nullptr)
    , m_averageWaitTimeLabel(nullptr)
    , m_peakHourLabel(nullptr)
    , m_criticalProgressBar(nullptr)
    , m_urgentProgressBar(nullptr)
    , m_delayedProgressBar(nullptr)
    , m_minimalProgressBar(nullptr)
    , m_reportArea(nullptr)
    , m_refreshButton(nullptr)
    , m_exportButton(nullptr)
    , m_printButton(nullptr)
    , m_databaseManager(dbManager)
    , m_isUpdating(false)
{
    setupUI();
    setWindowTitle("Statistics and Reports");
    setModal(true);
    resize(900, 700);
}

StatisticsDialog::~StatisticsDialog() {
}

void StatisticsDialog::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    
    // Statistics group
    QGroupBox* statsGroup = new QGroupBox("Current Statistics", this);
    m_statsLayout = new QGridLayout(statsGroup);
    
    // Create labels
    m_statsLayout->addWidget(new QLabel("Total Patients:"), 0, 0);
    m_totalPatientsLabel = new QLabel("0", this);
    m_totalPatientsLabel->setStyleSheet("font-weight: bold; color: #2c3e50; font-size: 14px;");
    m_statsLayout->addWidget(m_totalPatientsLabel, 0, 1);
    
    m_statsLayout->addWidget(new QLabel("Critical (Red):"), 1, 0);
    m_criticalPatientsLabel = new QLabel("0", this);
    m_criticalPatientsLabel->setStyleSheet("font-weight: bold; color: #e74c3c; font-size: 14px;");
    m_statsLayout->addWidget(m_criticalPatientsLabel, 1, 1);
    
    m_statsLayout->addWidget(new QLabel("Urgent (Orange):"), 2, 0);
    m_urgentPatientsLabel = new QLabel("0", this);
    m_urgentPatientsLabel->setStyleSheet("font-weight: bold; color: #f39c12; font-size: 14px;");
    m_statsLayout->addWidget(m_urgentPatientsLabel, 2, 1);
    
    m_statsLayout->addWidget(new QLabel("Delayed (Yellow):"), 3, 0);
    m_delayedPatientsLabel = new QLabel("0", this);
    m_delayedPatientsLabel->setStyleSheet("font-weight: bold; color: #f1c40f; font-size: 14px;");
    m_statsLayout->addWidget(m_delayedPatientsLabel, 3, 1);
    
    m_statsLayout->addWidget(new QLabel("Minimal (Green):"), 4, 0);
    m_minimalPatientsLabel = new QLabel("0", this);
    m_minimalPatientsLabel->setStyleSheet("font-weight: bold; color: #27ae60; font-size: 14px;");
    m_statsLayout->addWidget(m_minimalPatientsLabel, 4, 1);
    
    m_statsLayout->addWidget(new QLabel("Average Wait Time:"), 5, 0);
    m_averageWaitTimeLabel = new QLabel("0 min", this);
    m_averageWaitTimeLabel->setStyleSheet("font-weight: bold; color: #8e44ad; font-size: 14px;");
    m_statsLayout->addWidget(m_averageWaitTimeLabel, 5, 1);
    
    m_statsLayout->addWidget(new QLabel("Peak Hour:"), 6, 0);
    m_peakHourLabel = new QLabel("N/A", this);
    m_peakHourLabel->setStyleSheet("font-weight: bold; color: #3498db; font-size: 14px;");
    m_statsLayout->addWidget(m_peakHourLabel, 6, 1);
    
    m_mainLayout->addWidget(statsGroup);
    
    // Progress bars group
    QGroupBox* progressGroup = new QGroupBox("Triage Distribution", this);
    QVBoxLayout* progressLayout = new QVBoxLayout(progressGroup);
    
    // Create progress bars
    m_criticalProgressBar = new QProgressBar(this);
    m_criticalProgressBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #e74c3c; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    progressLayout->addWidget(new QLabel("Critical"));
    progressLayout->addWidget(m_criticalProgressBar);
    
    m_urgentProgressBar = new QProgressBar(this);
    m_urgentProgressBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #f39c12; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    progressLayout->addWidget(new QLabel("Urgent"));
    progressLayout->addWidget(m_urgentProgressBar);
    
    m_delayedProgressBar = new QProgressBar(this);
    m_delayedProgressBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #f1c40f; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    progressLayout->addWidget(new QLabel("Delayed"));
    progressLayout->addWidget(m_delayedProgressBar);
    
    m_minimalProgressBar = new QProgressBar(this);
    m_minimalProgressBar->setStyleSheet(
        "QProgressBar::chunk { background-color: #27ae60; }"
        "QProgressBar { text-align: center; font-weight: bold; }"
    );
    progressLayout->addWidget(new QLabel("Minimal"));
    progressLayout->addWidget(m_minimalProgressBar);
    
    m_mainLayout->addWidget(progressGroup);
    
    // Report area
    m_reportArea = new QTextEdit(this);
    m_reportArea->setReadOnly(true);
    m_reportArea->setMaximumHeight(200);
    m_reportArea->setStyleSheet(
        "QTextEdit {"
        "  background-color: #f8f9fa;"
        "  border: 1px solid #dee2e6;"
        "  border-radius: 4px;"
        "  padding: 10px;"
        "  font-family: 'Consolas', 'Monaco', monospace;"
        "}"
    );
    m_mainLayout->addWidget(new QLabel("Generated Report:"));
    m_mainLayout->addWidget(m_reportArea);
    
    // Buttons
    m_buttonLayout = new QHBoxLayout();
    
    m_refreshButton = new QPushButton("Refresh", this);
    m_refreshButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
    );
    connect(m_refreshButton, &QPushButton::clicked, this, &StatisticsDialog::onRefreshClicked);
    m_buttonLayout->addWidget(m_refreshButton);
    
    m_exportButton = new QPushButton("Export CSV", this);
    m_exportButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #229954; }"
    );
    connect(m_exportButton, &QPushButton::clicked, this, &StatisticsDialog::onExportClicked);
    m_buttonLayout->addWidget(m_exportButton);
    
    m_printButton = new QPushButton("Print", this);
    m_printButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #8e44ad;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #7d3c98; }"
    );
    connect(m_printButton, &QPushButton::clicked, this, &StatisticsDialog::onPrintClicked);
    m_buttonLayout->addWidget(m_printButton);
    
    m_buttonLayout->addStretch();
    
    QPushButton* closeButton = new QPushButton("Close", this);
    closeButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #95a5a6;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #7f8c8d; }"
    );
    connect(closeButton, &QPushButton::clicked, this, &QDialog::reject);
    m_buttonLayout->addWidget(closeButton);
    
    m_mainLayout->addLayout(m_buttonLayout);
    
    // Initial update
    updateStatistics();
}

void StatisticsDialog::updateStatistics() {
    if (!m_databaseManager || m_isUpdating) return;
    
    m_isUpdating = true;
    
    DatabaseStats stats = m_databaseManager->getStatistics();
    
    // Update labels
    m_totalPatientsLabel->setText(QString::number(stats.totalPatients));
    m_criticalPatientsLabel->setText(QString::number(stats.criticalPatients));
    m_urgentPatientsLabel->setText(QString::number(stats.urgentPatients));
    m_delayedPatientsLabel->setText(QString::number(stats.delayedPatients));
    m_minimalPatientsLabel->setText(QString::number(stats.minimalPatients));
    
    // Calculate average wait time (simplified)
    int averageWait = 0;
    if (stats.totalPatients > 0) {
        averageWait = 45; // Placeholder - would need actual calculation
    }
    m_averageWaitTimeLabel->setText(QString("%1 min").arg(averageWait));
    
    // Peak hour (simplified)
    m_peakHourLabel->setText("14:00-15:00"); // Placeholder
    
    // Update progress bars
    if (stats.totalPatients > 0) {
        int criticalPercent = (stats.criticalPatients * 100) / stats.totalPatients;
        int urgentPercent = (stats.urgentPatients * 100) / stats.totalPatients;
        int delayedPercent = (stats.delayedPatients * 100) / stats.totalPatients;
        int minimalPercent = (stats.minimalPatients * 100) / stats.totalPatients;
        
        m_criticalProgressBar->setValue(criticalPercent);
        m_urgentProgressBar->setValue(urgentPercent);
        m_delayedProgressBar->setValue(delayedPercent);
        m_minimalProgressBar->setValue(minimalPercent);
    } else {
        m_criticalProgressBar->setValue(0);
        m_urgentProgressBar->setValue(0);
        m_delayedProgressBar->setValue(0);
        m_minimalProgressBar->setValue(0);
    }
    
    // Generate report
    generateReport();
    
    m_isUpdating = false;
}

void StatisticsDialog::generateReport() {
    if (!m_databaseManager) return;
    
    string report = m_databaseManager->generateReport();
    m_reportArea->setPlainText(QString::fromStdString(report));
}

void StatisticsDialog::onRefreshClicked() {
    updateStatistics();
}

void StatisticsDialog::onExportClicked() {
    exportToCSV();
}

void StatisticsDialog::onPrintClicked() {
    QMessageBox::information(this, "Print", "Print functionality would be implemented here.");
}

void StatisticsDialog::exportToCSV() {
    if (!m_databaseManager) return;
    
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Export Statistics",
        QString("emergency_stats_%1.csv").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
        "CSV Files (*.csv)"
    );
    
    if (!fileName.isEmpty()) {
        m_databaseManager->exportToCSV(fileName.toStdString());
        QMessageBox::information(this, "Export Successful", 
                QString("Statistics exported to: %1").arg(fileName));
    } else {
        QMessageBox::warning(this, "Export Failed", 
                "Failed to export statistics to CSV file.");
    }
}
