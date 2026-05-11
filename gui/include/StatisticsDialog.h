#ifndef STATISTICSDIALOG_H
#define STATISTICSDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QTextEdit>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"

using namespace std;

class StatisticsDialog : public QDialog {
    Q_OBJECT

public:
    explicit StatisticsDialog(DatabaseManager* dbManager, QWidget *parent = nullptr);
    ~StatisticsDialog();

private slots:
    void onRefreshClicked();
    void onExportClicked();
    void onPrintClicked();

private:
    void setupUI();
    void updateStatistics();
    void generateReport();
    void exportToCSV();

    QVBoxLayout* m_mainLayout;
    QGridLayout* m_statsLayout;
    QHBoxLayout* m_buttonLayout;
    
    // Statistics displays
    QLabel* m_totalPatientsLabel;
    QLabel* m_criticalPatientsLabel;
    QLabel* m_urgentPatientsLabel;
    QLabel* m_delayedPatientsLabel;
    QLabel* m_minimalPatientsLabel;
    QLabel* m_averageWaitTimeLabel;
    QLabel* m_peakHourLabel;
    
    // Progress bars
    QProgressBar* m_criticalProgressBar;
    QProgressBar* m_urgentProgressBar;
    QProgressBar* m_delayedProgressBar;
    QProgressBar* m_minimalProgressBar;
    
    // Report area
    QTextEdit* m_reportArea;
    
    // Buttons
    QPushButton* m_refreshButton;
    QPushButton* m_exportButton;
    QPushButton* m_printButton;
    
    DatabaseManager* m_databaseManager;
    bool m_isUpdating;
};

#endif // STATISTICSDIALOG_H
