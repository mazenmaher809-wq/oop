#ifndef PATIENTQUEUEWIDGET_H
#define PATIENTQUEUEWIDGET_H

#include <QtWidgets/QWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QProgressBar>
#include <QtCore/QTimer>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"

using namespace std;

class PatientQueueWidget : public QWidget {
    Q_OBJECT

public:
    explicit PatientQueueWidget(QWidget *parent = nullptr);
    ~PatientQueueWidget();

    void refreshQueue();
    void setDatabaseManager(DatabaseManager* dbManager);

private slots:
    void onRefreshClicked();
    void onPatientSelected(int row, int column);
    void onUpdateTimer();

private:
    void setupUI();
    void updateQueueDisplay();
    void updateStatistics();

    QVBoxLayout* m_mainLayout;
    QTableWidget* m_queueTable;
    QLabel* m_statisticsLabel;
    QPushButton* m_refreshButton;
    QProgressBar* m_loadingBar;
    QTimer* m_updateTimer;
    
    DatabaseManager* m_databaseManager;
    bool m_isLoading;
};

#endif // PATIENTQUEUEWIDGET_H
