#ifndef EMERGENCYOPERATIONSDIALOG_H
#define EMERGENCYOPERATIONSDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QSpinBox>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"
#include "../include/EmergencySorter.h"

using namespace std;

class EmergencyOperationsDialog : public QDialog {
    Q_OBJECT

public:
    explicit EmergencyOperationsDialog(DatabaseManager* dbManager, EmergencySorter* sorter, QWidget *parent = nullptr);
    ~EmergencyOperationsDialog();

private slots:
    void onCodeBlueClicked();
    void onMassCasualtyClicked();
    void onOptimizeClicked();
    void onTopPriorityClicked();
    void onRefreshClicked();

private:
    void setupUI();
    void updateStatus();
    void handleCodeBlue();
    void handleMassCasualty(int patientCount);
    void optimizeForCurrentLoad();
    void displayTopPriorityPatients(int count);

    QVBoxLayout* m_mainLayout;
    QGridLayout* m_operationsLayout;
    QHBoxLayout* m_buttonLayout;
    
    // Status displays
    QLabel* m_systemStatusLabel;
    QLabel* m_currentLoadLabel;
    QLabel* m_queueSizeLabel;
    QProgressBar* m_systemLoadBar;
    QTextEdit* m_logArea;
    
    // Operation buttons
    QPushButton* m_codeBlueButton;
    QPushButton* m_massCasualtyButton;
    QPushButton* m_optimizeButton;
    QPushButton* m_topPriorityButton;
    QPushButton* m_refreshButton;
    
    // Input for mass casualty
    QSpinBox* m_patientCountSpinBox;
    
    DatabaseManager* m_databaseManager;
    EmergencySorter* m_emergencySorter;
    bool m_isProcessing;
};

#endif // EMERGENCYOPERATIONSDIALOG_H
