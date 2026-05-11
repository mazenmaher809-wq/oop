#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QStatusBar>

using namespace std;
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QSplitter>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"
#include "../include/AISymptomAnalyzer.h"
#include "../include/EmergencySorter.h"
#include "../include/HardwareDevice.h"

class PatientRegistrationDialog;
class VitalSignsDialog;
class AISymptomDialog;
class PatientSearchDialog;
class StatisticsDialog;
class EmergencyOperationsDialog;
class PatientDetailsDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Menu actions
    void registerNewPatient();
    void measureVitalSigns();
    void performAIAnalysis();
    void searchPatient();
    void viewStatistics();
    void openEmergencyOperations();
    void backupDatabase();
    void restoreDatabase();
    void aboutApplication();
    
    // Toolbar actions
    void quickPatientRegistration();
    void quickVitalSigns();
    void quickAIAnalysis();
    void refreshQueue();
    
    // Data updates
    void updatePatientQueue();
    void updateStatistics();
    void updateStatusBar();
    
    // Table interactions
    void onPatientTableDoubleClicked(int row, int column);
    void onPatientTableSelectionChanged();
    
    // Emergency alerts
    void onCodeBlueTriggered();
    void onCriticalPatientAdded(const Patient& patient);

private:
    // UI Setup
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupCentralWidget();
    void setupPatientQueueTable();
    void setupStatisticsPanel();
    void setupQuickActionsPanel();
    
    // Styling
    void applyStyleSheet();
    void setupAnimations();
    
    // Data management
    void initializeBackend();
    void loadInitialData();
    void refreshAllData();
    
    // UI Components
    QWidget *m_centralWidget;
    QSplitter *m_mainSplitter;
    QTabWidget *m_tabWidget;
    
    // Left panel - Patient Queue
    QGroupBox *m_queueGroupBox;
    QTableWidget *m_patientTableWidget;
    QPushButton *m_refreshQueueButton;
    QLabel *m_queueStatusLabel;
    
    // Right panel - Statistics and Quick Actions
    QTabWidget *m_rightTabWidget;
    
    // Statistics Tab
    QWidget *m_statsWidget;
    QGroupBox *m_overallStatsGroupBox;
    QLabel *m_totalPatientsLabel;
    QLabel *m_criticalPatientsLabel;
    QLabel *m_urgentPatientsLabel;
    QLabel *m_averageWaitTimeLabel;
    QProgressBar *m_capacityProgressBar;
    
    // Quick Actions Tab
    QWidget *m_quickActionsWidget;
    QGroupBox *m_quickActionsGroupBox;
    QPushButton *m_registerPatientButton;
    QPushButton *m_measureVitalsButton;
    QPushButton *m_aiAnalysisButton;
    QPushButton *m_searchPatientButton;
    QPushButton *m_emergencyButton;
    
    // Status Bar
    QLabel *m_statusLabel;
    QLabel *m_timeLabel;
    QLabel *m_patientCountLabel;
    QProgressBar *m_systemLoadProgressBar;
    
    // Backend Components
    DatabaseManager *m_databaseManager;
    AISymptomAnalyzer *m_aiAnalyzer;
    EmergencySorter *m_emergencySorter;
    HardwareDevice *m_hardwareDevice;
    
    // Dialogs
    PatientRegistrationDialog *m_patientRegistrationDialog;
    VitalSignsDialog *m_vitalSignsDialog;
    AISymptomDialog *m_aiSymptomDialog;
    PatientSearchDialog *m_patientSearchDialog;
    StatisticsDialog *m_statisticsDialog;
    EmergencyOperationsDialog *m_emergencyOperationsDialog;
    PatientDetailsDialog *m_patientDetailsDialog;
    
    // Timers
    QTimer *m_updateTimer;
    QTimer *m_clockTimer;
    
    // State
    bool m_isConnected;
    int m_totalPatients;
    int m_criticalPatients;
    
    // Helper methods
    void populatePatientTable();
    void updatePatientRow(int row, const Patient& patient);
    void clearPatientTable();
    Patient getSelectedPatient();
    void showPatientDetails(const Patient& patient);
    void showEmergencyAlert(const QString& message);
    void updateCapacityIndicator();
    
    // Color coding for triage levels
    QColor getTriageColor(TriageLevel level);
    QString getTriageIcon(TriageLevel level);
    
    // Animations
    void animatePatientAddition(int row);
    void animateEmergencyAlert();
    void animateStatusBarUpdate();
};

#endif // MAINWINDOW_H
