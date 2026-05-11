#ifndef PATIENTSEARCHDIALOG_H
#define PATIENTSEARCHDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>

#include "../include/Patient.h"
#include "../include/DatabaseManager.h"

using namespace std;

class PatientSearchDialog : public QDialog {
    Q_OBJECT

public:
    explicit PatientSearchDialog(DatabaseManager* dbManager, QWidget *parent = nullptr);
    ~PatientSearchDialog();

private slots:
    void onSearchClicked();
    void onClearClicked();
    void onPatientSelected(int row, int column);
    void onViewDetailsClicked();
    void onSearchTextChanged(const QString& text);

private:
    void setupUI();
    void performSearch();
    void clearResults();
    void updateSearchButton();

    QVBoxLayout* m_mainLayout;
    QGridLayout* m_searchLayout;
    QHBoxLayout* m_buttonLayout;
    
    // Search controls
    QComboBox* m_searchTypeCombo;
    QLineEdit* m_searchInput;
    QPushButton* m_searchButton;
    QPushButton* m_clearButton;
    QPushButton* m_viewDetailsButton;
    
    // Results
    QTableWidget* m_resultsTable;
    QLabel* m_statusLabel;
    
    DatabaseManager* m_databaseManager;
    int m_selectedPatientId;
    bool m_isSearching;
};

#endif // PATIENTSEARCHDIALOG_H
