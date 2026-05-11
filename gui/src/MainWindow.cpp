#include "../include/MainWindow.h"
#include "../include/PatientRegistrationDialog.h"
#include "../include/VitalSignsDialog.h"
#include "../include/AISymptomDialog.h"
#include "../include/PatientSearchDialog.h"
#include "../include/StatisticsDialog.h"
#include "../include/EmergencyOperationsDialog.h"
#include "../include/PatientDetailsDialog.h"

#include <QtWidgets/QApplication>

using namespace std;
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QFileDialog>
#include <QtCore/QTimer>
#include <QtCore/QDateTime>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QParallelAnimationGroup>
#include <QtGui/QPalette>
#include <QtGui/QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_centralWidget(nullptr)
    , m_mainSplitter(nullptr)
    , m_tabWidget(nullptr)
    , m_queueGroupBox(nullptr)
    , m_patientTableWidget(nullptr)
    , m_refreshQueueButton(nullptr)
    , m_queueStatusLabel(nullptr)
    , m_rightTabWidget(nullptr)
    , m_statsWidget(nullptr)
    , m_overallStatsGroupBox(nullptr)
    , m_totalPatientsLabel(nullptr)
    , m_criticalPatientsLabel(nullptr)
    , m_urgentPatientsLabel(nullptr)
    , m_averageWaitTimeLabel(nullptr)
    , m_capacityProgressBar(nullptr)
    , m_quickActionsWidget(nullptr)
    , m_quickActionsGroupBox(nullptr)
    , m_registerPatientButton(nullptr)
    , m_measureVitalsButton(nullptr)
    , m_aiAnalysisButton(nullptr)
    , m_searchPatientButton(nullptr)
    , m_emergencyButton(nullptr)
    , m_statusLabel(nullptr)
    , m_timeLabel(nullptr)
    , m_patientCountLabel(nullptr)
    , m_systemLoadProgressBar(nullptr)
    , m_databaseManager(nullptr)
    , m_aiAnalyzer(nullptr)
    , m_emergencySorter(nullptr)
    , m_hardwareDevice(nullptr)
    , m_patientRegistrationDialog(nullptr)
    , m_vitalSignsDialog(nullptr)
    , m_aiSymptomDialog(nullptr)
    , m_patientSearchDialog(nullptr)
    , m_statisticsDialog(nullptr)
    , m_emergencyOperationsDialog(nullptr)
    , m_patientDetailsDialog(nullptr)
    , m_updateTimer(nullptr)
    , m_clockTimer(nullptr)
    , m_isConnected(false)
    , m_totalPatients(0)
    , m_criticalPatients(0)
{
    initializeBackend();
    setupUI();
    applyStyleSheet();
    setupAnimations();
    loadInitialData();
    
    // Setup timers
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &MainWindow::updatePatientQueue);
    m_updateTimer->start(5000); // Update every 5 seconds
    
    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &MainWindow::updateStatusBar);
    m_clockTimer->start(1000); // Update every second
    
    updateStatusBar();
}

MainWindow::~MainWindow()
{
    // Dialogs are automatically deleted by Qt's parent-child system
}

void MainWindow::setupUI()
{
    // Setup central widget
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    // Setup main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(m_centralWidget);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // Create main splitter
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    m_mainSplitter->setHandleWidth(1);
    m_mainSplitter->setChildrenCollapsible(false);
    
    setupCentralWidget();
    
    mainLayout->addWidget(m_mainSplitter);
    
    // Setup menu bar
    setupMenuBar();
    
    // Setup toolbar
    setupToolBar();
    
    // Setup status bar
    setupStatusBar();
    
    // Set window properties
    setWindowTitle("Emergency Management System");
    setMinimumSize(1200, 600);
    resize(1400, 800);
}

void MainWindow::setupMenuBar()
{
    // File Menu
    QMenu *fileMenu = menuBar()->addMenu("File");
    
    QAction *registerAction = new QAction("Register Patient", this);
    registerAction->setShortcut(QKeySequence("Ctrl+N"));
    registerAction->setIcon(QIcon(":/icons/patient.png"));
    connect(registerAction, &QAction::triggered, this, &MainWindow::registerNewPatient);
    fileMenu->addAction(registerAction);
    
    fileMenu->addSeparator();
    
    QAction *backupAction = new QAction("Backup Database", this);
    backupAction->setIcon(QIcon(":/icons/database.png"));
    connect(backupAction, &QAction::triggered, this, &MainWindow::backupDatabase);
    fileMenu->addAction(backupAction);
    
    QAction *restoreAction = new QAction("Restore Database", this);
    restoreAction->setIcon(QIcon(":/icons/database.png"));
    connect(restoreAction, &QAction::triggered, this, &MainWindow::restoreDatabase);
    fileMenu->addAction(restoreAction);
    
    fileMenu->addSeparator();
    
    QAction *exitAction = new QAction("Exit", this);
    exitAction->setShortcut(QKeySequence("Ctrl+Q"));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAction);
    
    // Patients Menu
    QMenu *patientsMenu = menuBar()->addMenu("Patients");
    patientsMenu->addAction(registerAction);
    
    QAction *searchAction = new QAction("Search Patient", this);
    searchAction->setShortcut(QKeySequence("Ctrl+F"));
    searchAction->setIcon(QIcon(":/icons/search.png"));
    connect(searchAction, &QAction::triggered, this, &MainWindow::searchPatient);
    patientsMenu->addAction(searchAction);
    
    QAction *measureAction = new QAction("Measure Vitals", this);
    measureAction->setShortcut(QKeySequence("Ctrl+M"));
    measureAction->setIcon(QIcon(":/icons/heart.png"));
    connect(measureAction, &QAction::triggered, this, &MainWindow::measureVitalSigns);
    patientsMenu->addAction(measureAction);
    
    QAction *aiAction = new QAction("AI Analysis", this);
    aiAction->setShortcut(QKeySequence("Ctrl+A"));
    aiAction->setIcon(QIcon(":/icons/ai.png"));
    connect(aiAction, &QAction::triggered, this, &MainWindow::performAIAnalysis);
    patientsMenu->addAction(aiAction);
    
    // Tools Menu
    QMenu *toolsMenu = menuBar()->addMenu("Tools");
    
    QAction *emergencyAction = new QAction("Emergency Operations", this);
    emergencyAction->setShortcut(QKeySequence("Ctrl+E"));
    emergencyAction->setIcon(QIcon(":/icons/emergency.png"));
    connect(emergencyAction, &QAction::triggered, this, &MainWindow::openEmergencyOperations);
    toolsMenu->addAction(emergencyAction);
    
    QAction *statsAction = new QAction("Statistics", this);
    statsAction->setShortcut(QKeySequence("Ctrl+S"));
    statsAction->setIcon(QIcon(":/icons/statistics.png"));
    connect(statsAction, &QAction::triggered, this, &MainWindow::viewStatistics);
    toolsMenu->addAction(statsAction);
    
    // Help Menu
    QMenu *helpMenu = menuBar()->addMenu("Help");
    
    QAction *aboutAction = new QAction("About", this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::aboutApplication);
    helpMenu->addAction(aboutAction);
}

void MainWindow::setupToolBar()
{
    QToolBar *toolBar = addToolBar("Main Toolbar");
    toolBar->setMovable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->setIconSize(QSize(24, 24));
    
    QAction *registerAction = new QAction(QIcon(":/icons/patient.png"), "Register Patient", this);
    connect(registerAction, &QAction::triggered, this, &MainWindow::quickPatientRegistration);
    toolBar->addAction(registerAction);
    
    QAction *measureAction = new QAction(QIcon(":/icons/heart.png"), "Measure Vitals", this);
    connect(measureAction, &QAction::triggered, this, &MainWindow::quickVitalSigns);
    toolBar->addAction(measureAction);
    
    QAction *aiAction = new QAction(QIcon(":/icons/ai.png"), "AI Analysis", this);
    connect(aiAction, &QAction::triggered, this, &MainWindow::quickAIAnalysis);
    toolBar->addAction(aiAction);
    
    toolBar->addSeparator();
    
    QAction *searchAction = new QAction(QIcon(":/icons/search.png"), "Search Patient", this);
    connect(searchAction, &QAction::triggered, this, &MainWindow::searchPatient);
    toolBar->addAction(searchAction);
    
    QAction *emergencyAction = new QAction(QIcon(":/icons/emergency.png"), "Emergency", this);
    connect(emergencyAction, &QAction::triggered, this, &MainWindow::openEmergencyOperations);
    toolBar->addAction(emergencyAction);
}

void MainWindow::setupStatusBar()
{
    QStatusBar *statusBar = this->statusBar();
    
    m_statusLabel = new QLabel("Ready");
    statusBar->addWidget(m_statusLabel);
    
    m_patientCountLabel = new QLabel("Patients: 0");
    statusBar->addWidget(m_patientCountLabel);
    
    m_systemLoadProgressBar = new QProgressBar();
    m_systemLoadProgressBar->setMaximumSize(100, 16);
    m_systemLoadProgressBar->setRange(0, 100);
    m_systemLoadProgressBar->setValue(0);
    statusBar->addWidget(m_systemLoadProgressBar);
    
    m_timeLabel = new QLabel("00:00:00");
    statusBar->addPermanentWidget(m_timeLabel);
}

void MainWindow::setupCentralWidget()
{
    // Left Panel - Patient Queue
    QWidget *leftPanel = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setSpacing(12);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    
    setupPatientQueueTable();
    leftLayout->addWidget(m_queueGroupBox);
    
    // Right Panel - Statistics and Quick Actions
    QWidget *rightPanel = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setSpacing(12);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    
    m_rightTabWidget = new QTabWidget();
    setupStatisticsPanel();
    setupQuickActionsPanel();
    
    rightLayout->addWidget(m_rightTabWidget);
    
    // Add panels to splitter
    m_mainSplitter->addWidget(leftPanel);
    m_mainSplitter->addWidget(rightPanel);
    m_mainSplitter->setStretchFactor(0, 3);
    m_mainSplitter->setStretchFactor(1, 1);
}

void MainWindow::setupPatientQueueTable()
{
    m_queueGroupBox = new QGroupBox("Patient Queue");
    m_queueGroupBox->setProperty("class", "card");
    QVBoxLayout *queueLayout = new QVBoxLayout(m_queueGroupBox);
    queueLayout->setSpacing(8);
    queueLayout->setContentsMargins(12, 12, 12, 12);
    
    // Header
    QHBoxLayout *headerLayout = new QHBoxLayout();
    m_queueStatusLabel = new QLabel("Queue Status: Active");
    m_queueStatusLabel->setProperty("class", "subtitle");
    headerLayout->addWidget(m_queueStatusLabel);
    
    headerLayout->addStretch();
    
    m_refreshQueueButton = new QPushButton("Refresh");
    m_refreshQueueButton->setIcon(QIcon(":/icons/queue.png"));
    m_refreshQueueButton->setProperty("class", "secondary");
    connect(m_refreshQueueButton, &QPushButton::clicked, this, &MainWindow::refreshQueue);
    headerLayout->addWidget(m_refreshQueueButton);
    
    queueLayout->addLayout(headerLayout);
    
    // Patient table
    m_patientTableWidget = new QTableWidget();
    m_patientTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_patientTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    m_patientTableWidget->setAlternatingRowColors(true);
    m_patientTableWidget->setSortingEnabled(true);
    m_patientTableWidget->horizontalHeader()->setStretchLastSection(true);
    m_patientTableWidget->verticalHeader()->setVisible(false);
    
    // Setup columns
    QStringList headers;
    headers << "ID" << "Name" << "Age" << "Gender" << "Triage" << "Priority" << "Wait Time" << "Status";
    m_patientTableWidget->setColumnCount(headers.size());
    m_patientTableWidget->setHorizontalHeaderLabels(headers);
    
    connect(m_patientTableWidget, &QTableWidget::cellDoubleClicked, this, &MainWindow::onPatientTableDoubleClicked);
    connect(m_patientTableWidget, &QTableWidget::itemSelectionChanged, this, &MainWindow::onPatientTableSelectionChanged);
    
    queueLayout->addWidget(m_patientTableWidget);
}

void MainWindow::setupStatisticsPanel()
{
    m_statsWidget = new QWidget();
    QVBoxLayout *statsLayout = new QVBoxLayout(m_statsWidget);
    statsLayout->setSpacing(12);
    statsLayout->setContentsMargins(12, 12, 12, 12);
    
    m_overallStatsGroupBox = new QGroupBox("Overall Statistics");
    m_overallStatsGroupBox->setProperty("class", "card");
    QGridLayout *statsGridLayout = new QGridLayout(m_overallStatsGroupBox);
    statsGridLayout->setSpacing(12);
    statsGridLayout->setContentsMargins(12, 12, 12, 12);
    
    m_totalPatientsLabel = new QLabel("Total Patients: 0");
    m_totalPatientsLabel->setProperty("class", "subtitle");
    statsGridLayout->addWidget(m_totalPatientsLabel, 0, 0);
    
    m_criticalPatientsLabel = new QLabel("Critical: 0");
    m_criticalPatientsLabel->setProperty("class", "critical");
    statsGridLayout->addWidget(m_criticalPatientsLabel, 0, 1);
    
    m_urgentPatientsLabel = new QLabel("Urgent: 0");
    m_urgentPatientsLabel->setProperty("class", "urgent");
    statsGridLayout->addWidget(m_urgentPatientsLabel, 1, 0);
    
    m_averageWaitTimeLabel = new QLabel("Avg Wait: 0 min");
    m_averageWaitTimeLabel->setProperty("class", "subtitle");
    statsGridLayout->addWidget(m_averageWaitTimeLabel, 1, 1);
    
    QLabel *capacityLabel = new QLabel("System Capacity");
    capacityLabel->setProperty("class", "subtitle");
    statsGridLayout->addWidget(capacityLabel, 2, 0, 1, 2);
    
    m_capacityProgressBar = new QProgressBar();
    m_capacityProgressBar->setRange(0, 100);
    m_capacityProgressBar->setValue(0);
    statsGridLayout->addWidget(m_capacityProgressBar, 3, 0, 1, 2);
    
    statsLayout->addWidget(m_overallStatsGroupBox);
    statsLayout->addStretch();
    
    m_rightTabWidget->addTab(m_statsWidget, "Statistics");
}

void MainWindow::setupQuickActionsPanel()
{
    m_quickActionsWidget = new QWidget();
    QVBoxLayout *quickActionsLayout = new QVBoxLayout(m_quickActionsWidget);
    quickActionsLayout->setSpacing(12);
    quickActionsLayout->setContentsMargins(12, 12, 12, 12);
    
    m_quickActionsGroupBox = new QGroupBox("Quick Actions");
    m_quickActionsGroupBox->setProperty("class", "card");
    QGridLayout *quickActionsGridLayout = new QGridLayout(m_quickActionsGroupBox);
    quickActionsGridLayout->setSpacing(12);
    quickActionsGridLayout->setContentsMargins(12, 12, 12, 12);
    
    m_registerPatientButton = new QPushButton("Register Patient");
    m_registerPatientButton->setIcon(QIcon(":/icons/patient.png"));
    m_registerPatientButton->setProperty("class", "primary");
    m_registerPatientButton->setMinimumHeight(40);
    connect(m_registerPatientButton, &QPushButton::clicked, this, &MainWindow::quickPatientRegistration);
    quickActionsGridLayout->addWidget(m_registerPatientButton, 0, 0);
    
    m_measureVitalsButton = new QPushButton("Measure Vitals");
    m_measureVitalsButton->setIcon(QIcon(":/icons/heart.png"));
    m_measureVitalsButton->setProperty("class", "primary");
    m_measureVitalsButton->setMinimumHeight(40);
    connect(m_measureVitalsButton, &QPushButton::clicked, this, &MainWindow::quickVitalSigns);
    quickActionsGridLayout->addWidget(m_measureVitalsButton, 0, 1);
    
    m_aiAnalysisButton = new QPushButton("AI Analysis");
    m_aiAnalysisButton->setIcon(QIcon(":/icons/ai.png"));
    m_aiAnalysisButton->setProperty("class", "primary");
    m_aiAnalysisButton->setMinimumHeight(40);
    connect(m_aiAnalysisButton, &QPushButton::clicked, this, &MainWindow::quickAIAnalysis);
    quickActionsGridLayout->addWidget(m_aiAnalysisButton, 1, 0);
    
    m_searchPatientButton = new QPushButton("Search Patient");
    m_searchPatientButton->setIcon(QIcon(":/icons/search.png"));
    m_searchPatientButton->setProperty("class", "secondary");
    m_searchPatientButton->setMinimumHeight(40);
    connect(m_searchPatientButton, &QPushButton::clicked, this, &MainWindow::searchPatient);
    quickActionsGridLayout->addWidget(m_searchPatientButton, 1, 1);
    
    m_emergencyButton = new QPushButton("Emergency Operations");
    m_emergencyButton->setIcon(QIcon(":/icons/emergency.png"));
    m_emergencyButton->setProperty("class", "emergency");
    m_emergencyButton->setMinimumHeight(50);
    connect(m_emergencyButton, &QPushButton::clicked, this, &MainWindow::openEmergencyOperations);
    quickActionsGridLayout->addWidget(m_emergencyButton, 2, 0, 1, 2);
    
    quickActionsLayout->addWidget(m_quickActionsGroupBox);
    quickActionsLayout->addStretch();
    
    m_rightTabWidget->addTab(m_quickActionsWidget, "Quick Actions");
}

void MainWindow::applyStyleSheet()
{
    QFile styleFile(":/styles/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString style = styleFile.readAll();
        qApp->setStyleSheet(style);
        styleFile.close();
    }
}

void MainWindow::setupAnimations()
{
    // Smooth transitions and animations can be set up here
    // For now, the stylesheet handles most visual effects
}

void MainWindow::initializeBackend()
{
    m_databaseManager = new DatabaseManager();
    m_aiAnalyzer = new AISymptomAnalyzer();
    m_emergencySorter = new EmergencySorter(m_databaseManager, m_aiAnalyzer);
    m_hardwareDevice = new HardwareDevice();
    
    if (!m_databaseManager->initializeDatabase()) {
        QMessageBox::critical(this, "Error", "Failed to initialize database!");
    }
}

void MainWindow::loadInitialData()
{
    refreshAllData();
}

void MainWindow::refreshAllData()
{
    updatePatientQueue();
    updateStatistics();
    updateStatusBar();
}

// Slot implementations
void MainWindow::registerNewPatient()
{
    if (!m_patientRegistrationDialog) {
        m_patientRegistrationDialog = new PatientRegistrationDialog(m_databaseManager, m_emergencySorter, this);
    }
    
    if (m_patientRegistrationDialog->exec() == QDialog::Accepted) {
        updatePatientQueue();
        updateStatistics();
        m_statusLabel->setText("Patient registered successfully");
    }
}

void MainWindow::measureVitalSigns()
{
    if (!m_vitalSignsDialog) {
        m_vitalSignsDialog = new VitalSignsDialog(m_hardwareDevice, m_databaseManager, this);
    }
    
    if (m_vitalSignsDialog->exec() == QDialog::Accepted) {
        updatePatientQueue();
        updateStatistics();
        m_statusLabel->setText("Vital signs measured successfully");
    }
}

void MainWindow::performAIAnalysis()
{
    if (!m_aiSymptomDialog) {
        m_aiSymptomDialog = new AISymptomDialog(m_aiAnalyzer, m_databaseManager, this);
    }
    
    if (m_aiSymptomDialog->exec() == QDialog::Accepted) {
        updatePatientQueue();
        updateStatistics();
        m_statusLabel->setText("AI analysis completed");
    }
}

void MainWindow::searchPatient()
{
    if (!m_patientSearchDialog) {
        m_patientSearchDialog = new PatientSearchDialog(m_databaseManager, this);
    }
    
    if (m_patientSearchDialog->exec() == QDialog::Accepted) {
        Patient selectedPatient = m_patientSearchDialog->getSelectedPatient();
        if (selectedPatient.getPatientId() != -1) {
            showPatientDetails(selectedPatient);
        }
    }
}

void MainWindow::viewStatistics()
{
    if (!m_statisticsDialog) {
        m_statisticsDialog = new StatisticsDialog(m_databaseManager, this);
    }
    
    m_statisticsDialog->refreshData();
    m_statisticsDialog->exec();
}

void MainWindow::openEmergencyOperations()
{
    if (!m_emergencyOperationsDialog) {
        m_emergencyOperationsDialog = new EmergencyOperationsDialog(m_emergencySorter, this);
    }
    
    if (m_emergencyOperationsDialog->exec() == QDialog::Accepted) {
        refreshAllData();
        m_statusLabel->setText("Emergency operations completed");
    }
}

void MainWindow::backupDatabase()
{
    QString backupPath = QFileDialog::getExistingDirectory(this, "Select Backup Directory");
    if (!backupPath.isEmpty()) {
        if (m_databaseManager->backupDatabase(backupPath.toStdString())) {
            QMessageBox::information(this, "Success", "Database backed up successfully!");
            m_statusLabel->setText("Database backup completed");
        } else {
            QMessageBox::warning(this, "Error", "Failed to backup database!");
        }
    }
}

void MainWindow::restoreDatabase()
{
    QString restorePath = QFileDialog::getExistingDirectory(this, "Select Restore Directory");
    if (!restorePath.isEmpty()) {
        if (m_databaseManager->restoreDatabase(restorePath.toStdString())) {
            refreshAllData();
            QMessageBox::information(this, "Success", "Database restored successfully!");
            m_statusLabel->setText("Database restored successfully");
        } else {
            QMessageBox::warning(this, "Error", "Failed to restore database!");
        }
    }
}

void MainWindow::aboutApplication()
{
    QMessageBox::about(this, "About Emergency Management System",
                      "Emergency Management System v1.0\n\n"
                      "A comprehensive hospital emergency case management system\n"
                      "with AI-powered triage and patient sorting.\n\n"
                      "Features:\n"
                      "• Patient registration and management\n"
                      "• AI symptom analysis\n"
                      "• Vital signs monitoring\n"
                      "• Advanced triage algorithms\n"
                      "• Real-time queue management\n"
                      "• Emergency operations support\n\n"
                      "© 2026 Emergency Management System");
}

void MainWindow::quickPatientRegistration()
{
    registerNewPatient();
}

void MainWindow::quickVitalSigns()
{
    measureVitalSigns();
}

void MainWindow::quickAIAnalysis()
{
    performAIAnalysis();
}

void MainWindow::refreshQueue()
{
    updatePatientQueue();
    m_statusLabel->setText("Queue refreshed");
}

void MainWindow::updatePatientQueue()
{
    populatePatientTable();
    updateCapacityIndicator();
}

void MainWindow::updateStatistics()
{
    DatabaseStats stats = m_databaseManager->getStatistics();
    
    m_totalPatients = stats.totalPatients;
    m_criticalPatients = stats.criticalPatients;
    
    m_totalPatientsLabel->setText(QString("Total Patients: %1").arg(stats.totalPatients));
    m_criticalPatientsLabel->setText(QString("Critical: %1").arg(stats.criticalPatients));
    m_urgentPatientsLabel->setText(QString("Urgent: %1").arg(stats.urgentPatients));
    m_averageWaitTimeLabel->setText(QString("Avg Wait: %1 min").arg(stats.averageWaitTime));
}

void MainWindow::updateStatusBar()
{
    QDateTime now = QDateTime::currentDateTime();
    m_timeLabel->setText(now.toString("hh:mm:ss"));
    
    m_patientCountLabel->setText(QString("Patients: %1").arg(m_totalPatients));
    
    // Update system load based on patient count
    int load = qMin(100, (m_totalPatients * 100) / 50); // Assume 50 patients is 100% capacity
    m_systemLoadProgressBar->setValue(load);
}

void MainWindow::onPatientTableDoubleClicked(int row, int column)
{
    Q_UNUSED(column);
    
    Patient patient = getSelectedPatient();
    if (patient.getPatientId() != -1) {
        showPatientDetails(patient);
    }
}

void MainWindow::onPatientTableSelectionChanged()
{
    // Update status based on selection
    Patient patient = getSelectedPatient();
    if (patient.getPatientId() != -1) {
        m_statusLabel->setText(QString("Selected: %1 (ID: %2)").arg(patient.getName()).arg(patient.getPatientId()));
    } else {
        m_statusLabel->setText("Ready");
    }
}

void MainWindow::populatePatientTable()
{
    clearPatientTable();
    
    std::vector<Patient> patients = m_emergencySorter->sortPatients();
    
    m_patientTableWidget->setRowCount(patients.size());
    
    for (size_t i = 0; i < patients.size(); ++i) {
        updatePatientRow(static_cast<int>(i), patients[i]);
    }
    
    // Resize columns to content
    m_patientTableWidget->resizeColumnsToContents();
}

void MainWindow::updatePatientRow(int row, const Patient& patient)
{
    // ID
    QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(patient.getPatientId()));
    m_patientTableWidget->setItem(row, 0, idItem);
    
    // Name
    QTableWidgetItem *nameItem = new QTableWidgetItem(QString::fromStdString(patient.getName()));
    m_patientTableWidget->setItem(row, 1, nameItem);
    
    // Age
    QTableWidgetItem *ageItem = new QTableWidgetItem(QString::number(patient.getAge()));
    m_patientTableWidget->setItem(row, 2, ageItem);
    
    // Gender
    QTableWidgetItem *genderItem = new QTableWidgetItem(QString::fromStdString(patient.getGender()));
    m_patientTableWidget->setItem(row, 3, genderItem);
    
    // Triage
    QString triageText = QString::fromStdString(patient.getTriageLevelString());
    QTableWidgetItem *triageItem = new QTableWidgetItem(triageText);
    QColor triageColor = getTriageColor(patient.getTriageLevel());
    triageItem->setBackground(triageColor);
    m_patientTableWidget->setItem(row, 4, triageItem);
    
    // Priority
    QTableWidgetItem *priorityItem = new QTableWidgetItem(QString::number(patient.getPriorityScore()));
    m_patientTableWidget->setItem(row, 5, priorityItem);
    
    // Wait Time
    int waitTime = m_emergencySorter->getEstimatedWaitTime(patient.getPatientId());
    QTableWidgetItem *waitItem = new QTableWidgetItem(QString("%1 min").arg(waitTime));
    m_patientTableWidget->setItem(row, 6, waitItem);
    
    // Status
    QString statusText = "Waiting";
    if (patient.getPriorityScore() > 80) {
        statusText = "Critical";
    } else if (patient.getPriorityScore() > 60) {
        statusText = "Urgent";
    }
    QTableWidgetItem *statusItem = new QTableWidgetItem(statusText);
    m_patientTableWidget->setItem(row, 7, statusItem);
}

void MainWindow::clearPatientTable()
{
    m_patientTableWidget->setRowCount(0);
}

Patient MainWindow::getSelectedPatient()
{
    int currentRow = m_patientTableWidget->currentRow();
    if (currentRow >= 0) {
        QTableWidgetItem *idItem = m_patientTableWidget->item(currentRow, 0);
        if (idItem) {
            int patientId = idItem->text().toInt();
            return m_databaseManager->loadPatient(patientId);
        }
    }
    
    return Patient(-1, "", 0, ""); // Return invalid patient
}

void MainWindow::showPatientDetails(const Patient& patient)
{
    if (!m_patientDetailsDialog) {
        m_patientDetailsDialog = new PatientDetailsDialog(m_databaseManager, m_emergencySorter, this);
    }
    
    m_patientDetailsDialog->setPatient(patient);
    m_patientDetailsDialog->exec();
}

void MainWindow::showEmergencyAlert(const QString& message)
{
    QMessageBox::warning(this, "Emergency Alert", message);
}

void MainWindow::updateCapacityIndicator()
{
    int capacity = qMin(100, (m_totalPatients * 100) / 50); // 50 patients = 100% capacity
    m_capacityProgressBar->setValue(capacity);
    
    if (capacity > 80) {
        m_capacityProgressBar->setStyleSheet("QProgressBar::chunk { background: #ef5350; }");
    } else if (capacity > 60) {
        m_capacityProgressBar->setStyleSheet("QProgressBar::chunk { background: #f57c00; }");
    } else {
        m_capacityProgressBar->setStyleSheet("QProgressBar::chunk { background: #66bb6a; }");
    }
}

QColor MainWindow::getTriageColor(TriageLevel level)
{
    switch (level) {
        case TriageLevel::IMMEDIATE:
            return QColor(255, 235, 238); // Light red
        case TriageLevel::URGENT:
            return QColor(255, 243, 224); // Light orange
        case TriageLevel::DELAYED:
            return QColor(255, 248, 225); // Light yellow
        case TriageLevel::MINIMAL:
            return QColor(232, 245, 233); // Light green
        default:
            return QColor(255, 255, 255); // White
    }
}

QString MainWindow::getTriageIcon(TriageLevel level)
{
    switch (level) {
        case TriageLevel::IMMEDIATE:
            return "🔴";
        case TriageLevel::URGENT:
            return "🟠";
        case TriageLevel::DELAYED:
            return "🟡";
        case TriageLevel::MINIMAL:
            return "🟢";
        default:
            return "⚪";
    }
}

void MainWindow::animatePatientAddition(int row)
{
    // Animation for new patient addition
    QPropertyAnimation *animation = new QPropertyAnimation(m_patientTableWidget, "geometry");
    animation->setDuration(500);
    animation->setStartValue(QRect(0, 0, m_patientTableWidget->width(), 0));
    animation->setEndValue(m_patientTableWidget->geometry());
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::animateEmergencyAlert()
{
    // Animation for emergency alerts
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(200);
    animation->setStartValue(1.0);
    animation->setEndValue(0.7);
    animation->setLoopCount(3); // Flash 3 times
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::animateStatusBarUpdate()
{
    // Smooth status bar updates
    QPropertyAnimation *animation = new QPropertyAnimation(m_statusLabel, "geometry");
    animation->setDuration(300);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::onCodeBlueTriggered()
{
    showEmergencyAlert("CODE BLUE - Critical patient requires immediate attention!");
    animateEmergencyAlert();
}

void MainWindow::onCriticalPatientAdded(const Patient& patient)
{
    QString message = QString("Critical patient added: %1 (ID: %2)")
                    .arg(QString::fromStdString(patient.getName()))
                    .arg(patient.getPatientId());
    m_statusLabel->setText(message);
    onCodeBlueTriggered();
}
