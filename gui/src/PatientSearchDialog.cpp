#include "../include/PatientSearchDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QHeaderView>
#include <QtCore/QTimer>

using namespace std;

PatientSearchDialog::PatientSearchDialog(DatabaseManager* dbManager, QWidget *parent)
    : QDialog(parent)
    , m_mainLayout(nullptr)
    , m_searchLayout(nullptr)
    , m_buttonLayout(nullptr)
    , m_searchTypeCombo(nullptr)
    , m_searchInput(nullptr)
    , m_searchButton(nullptr)
    , m_clearButton(nullptr)
    , m_viewDetailsButton(nullptr)
    , m_resultsTable(nullptr)
    , m_statusLabel(nullptr)
    , m_databaseManager(dbManager)
    , m_selectedPatientId(-1)
    , m_isSearching(false)
{
    setupUI();
    setWindowTitle("Search Patient");
    setModal(true);
    resize(800, 600);
}

PatientSearchDialog::~PatientSearchDialog() {
}

void PatientSearchDialog::setupUI() {
    m_mainLayout = new QVBoxLayout(this);
    
    // Search group
    QGroupBox* searchGroup = new QGroupBox("Search Criteria", this);
    m_searchLayout = new QGridLayout(searchGroup);
    
    // Search type
    m_searchLayout->addWidget(new QLabel("Search By:"), 0, 0);
    m_searchTypeCombo = new QComboBox(this);
    m_searchTypeCombo->addItems({"Patient ID", "Name", "Triage Level", "Priority Range"});
    m_searchLayout->addWidget(m_searchTypeCombo, 0, 1);
    
    // Search input
    m_searchLayout->addWidget(new QLabel("Search Term:"), 1, 0);
    m_searchInput = new QLineEdit(this);
    m_searchInput->setPlaceholderText("Enter search term...");
    connect(m_searchInput, &QLineEdit::textChanged, this, &PatientSearchDialog::onSearchTextChanged);
    m_searchLayout->addWidget(m_searchInput, 1, 1);
    
    // Buttons
    m_searchButton = new QPushButton("Search", this);
    m_searchButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
        "QPushButton:disabled { background-color: #bdc3c7; }"
    );
    connect(m_searchButton, &QPushButton::clicked, this, &PatientSearchDialog::onSearchClicked);
    m_searchLayout->addWidget(m_searchButton, 1, 2);
    
    m_clearButton = new QPushButton("Clear", this);
    m_clearButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #e74c3c;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #c0392b; }"
    );
    connect(m_clearButton, &QPushButton::clicked, this, &PatientSearchDialog::onClearClicked);
    m_searchLayout->addWidget(m_clearButton, 1, 3);
    
    m_mainLayout->addWidget(searchGroup);
    
    // Results table
    m_resultsTable = new QTableWidget(this);
    m_resultsTable->setColumnCount(6);
    m_resultsTable->setHorizontalHeaderLabels({"ID", "Name", "Age", "Triage", "Priority", "Arrival Time"});
    m_resultsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_resultsTable->setAlternatingRowColors(true);
    m_resultsTable->horizontalHeader()->setStretchLastSection(true);
    
    // Style the table
    m_resultsTable->setStyleSheet(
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
    
    connect(m_resultsTable, &QTableWidget::cellClicked, this, &PatientSearchDialog::onPatientSelected);
    m_mainLayout->addWidget(m_resultsTable);
    
    // Status label
    m_statusLabel = new QLabel("Ready to search", this);
    m_statusLabel->setStyleSheet("color: #7f8c8d; font-style: italic; padding: 5px;");
    m_mainLayout->addWidget(m_statusLabel);
    
    // Bottom buttons
    m_buttonLayout = new QHBoxLayout();
    m_viewDetailsButton = new QPushButton("View Details", this);
    m_viewDetailsButton->setEnabled(false);
    m_viewDetailsButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 16px;"
        "  border-radius: 4px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #229954; }"
        "QPushButton:disabled { background-color: #bdc3c7; }"
    );
    connect(m_viewDetailsButton, &QPushButton::clicked, this, &PatientSearchDialog::onViewDetailsClicked);
    m_buttonLayout->addWidget(m_viewDetailsButton);
    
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
    
    updateSearchButton();
}

void PatientSearchDialog::onSearchTextChanged(const QString& text) {
    updateSearchButton();
}

void PatientSearchDialog::updateSearchButton() {
    bool canSearch = !m_searchInput->text().trimmed().isEmpty() && !m_isSearching;
    m_searchButton->setEnabled(canSearch);
}

void PatientSearchDialog::onSearchClicked() {
    if (m_isSearching) return;
    
    performSearch();
}

void PatientSearchDialog::performSearch() {
    if (!m_databaseManager) return;
    
    m_isSearching = true;
    m_searchButton->setEnabled(false);
    m_statusLabel->setText("Searching...");
    m_statusLabel->setStyleSheet("color: #f39c12; font-weight: bold; padding: 5px;");
    
    // Simulate search delay
    QTimer::singleShot(500, [this]() {
        QString searchText = m_searchInput->text().trimmed();
        int searchType = m_searchTypeCombo->currentIndex();
        
        vector<Patient> results;
        
        switch (searchType) {
            case 0: // Search by ID
                if (!searchText.isEmpty()) {
                    int patientId = searchText.toInt();
                    Patient patient = m_databaseManager->loadPatient(patientId);
                    if (patient.getPatientId() != -1) {
                        results.push_back(patient);
                    }
                }
                break;
                
            case 1: // Search by name
                if (!searchText.isEmpty()) {
                    results = m_databaseManager->searchPatientsByName(searchText.toStdString());
                }
                break;
                
            case 2: // Search by triage level
                // This would require additional database methods
                m_statusLabel->setText("Triage level search not implemented yet");
                m_statusLabel->setStyleSheet("color: #e74c3c; font-weight: bold; padding: 5px;");
                break;
                
            case 3: // Search by priority range
                // This would require additional database methods
                m_statusLabel->setText("Priority range search not implemented yet");
                m_statusLabel->setStyleSheet("color: #e74c3c; font-weight: bold; padding: 5px;");
                break;
        }
        
        // Display results
        m_resultsTable->setRowCount(results.size());
        
        for (size_t i = 0; i < results.size(); ++i) {
            const Patient& patient = results[i];
            
            m_resultsTable->setItem(i, 0, new QTableWidgetItem(QString::number(patient.getPatientId())));
            m_resultsTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(patient.getName())));
            m_resultsTable->setItem(i, 2, new QTableWidgetItem(QString::number(patient.getAge())));
            m_resultsTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(patient.getTriageLevelString())));
            m_resultsTable->setItem(i, 4, new QTableWidgetItem(QString::number(patient.getPriorityScore())));
            
            // Format arrival time
            time_t arrivalTime = patient.getArrivalTime();
            char timeStr[26];
            ctime_s(timeStr, sizeof(timeStr), &arrivalTime);
            QString formattedTime = QString(timeStr).trimmed();
            m_resultsTable->setItem(i, 5, new QTableWidgetItem(formattedTime));
            
            // Color code based on triage level
            for (int col = 0; col < 6; ++col) {
                QTableWidgetItem* item = m_resultsTable->item(i, col);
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
        
        m_resultsTable->resizeColumnsToContents();
        
        // Update status
        m_statusLabel->setText(QString("Found %1 patient(s)").arg(results.size()));
        m_statusLabel->setStyleSheet("color: #27ae60; font-weight: bold; padding: 5px;");
        
        m_isSearching = false;
        updateSearchButton();
    });
}

void PatientSearchDialog::onClearClicked() {
    clearResults();
    m_searchInput->clear();
    m_statusLabel->setText("Ready to search");
    m_statusLabel->setStyleSheet("color: #7f8c8d; font-style: italic; padding: 5px;");
    updateSearchButton();
}

void PatientSearchDialog::clearResults() {
    m_resultsTable->setRowCount(0);
    m_selectedPatientId = -1;
    m_viewDetailsButton->setEnabled(false);
}

void PatientSearchDialog::onPatientSelected(int row, int column) {
    Q_UNUSED(column);
    
    if (row < 0 || row >= m_resultsTable->rowCount()) return;
    
    m_selectedPatientId = m_resultsTable->item(row, 0)->text().toInt();
    m_viewDetailsButton->setEnabled(true);
}

void PatientSearchDialog::onViewDetailsClicked() {
    if (m_selectedPatientId == -1) return;
    
    if (!m_databaseManager) return;
    
    Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
    if (patient.getPatientId() != -1) {
        QString details = QString(
            "Patient Details:\n\n"
            "ID: %1\n"
            "Name: %2\n"
            "Age: %3\n"
            "Triage Level: %4\n"
            "Priority Score: %5"
        ).arg(patient.getPatientId())
         .arg(QString::fromStdString(patient.getName()))
         .arg(patient.getAge())
         .arg(QString::fromStdString(patient.getTriageLevelString()))
         .arg(patient.getPriorityScore());
        
        QMessageBox::information(this, "Patient Details", details);
    }
}
