#ifndef AISYMPTOMDIALOG_H
#define AISYMPTOMDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

using namespace std;
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QButtonGroup>
#include <QtCore/QTimer>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QParallelAnimationGroup>

#include "../include/Patient.h"
#include "../include/AISymptomAnalyzer.h"
#include "../include/DatabaseManager.h"
#include "../include/HardwareDevice.h"

class ChatWidget;
class DiagnosisResultWidget;
class SymptomAnalysisWidget;

class AISymptomDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AISymptomDialog(AISymptomAnalyzer* analyzer, DatabaseManager* dbManager, QWidget *parent = nullptr);
    ~AISymptomDialog();

private slots:
    void startAnalysis();
    void resetAnalysis();
    void onPatientSelected();
    void onSymptomEntered();
    void onQuestionAnswered();
    void onAnalysisComplete();
    void saveDiagnosis();
    void exportReport();
    void onVitalSignsUpdated();
    
    // Chat interface
    void onChatMessage();
    void processUserInput();
    void generateFollowUpQuestions();
    
    // Animation callbacks
    void animateThinking();
    void animateDiagnosisComplete();
    void animateProgress();

private:
    void setupUI();
    void setupPatientSelectionGroup();
    void setupSymptomInputGroup();
    void setupChatInterface();
    void setupVitalSignsGroup();
    void setupAnalysisGroup();
    void setupControlGroup();
    void setupConnections();
    void applyStyleSheet();
    
    // UI Components
    QVBoxLayout *m_mainLayout;
    
    // Patient Selection
    QGroupBox *m_patientSelectionGroupBox;
    QComboBox *m_patientComboBox;
    QPushButton *m_searchPatientButton;
    QLabel *m_selectedPatientLabel;
    
    // Symptom Input
    QGroupBox *m_symptomInputGroupBox;
    QTextEdit *m_symptomTextEdit;
    QLineEdit *m_quickSymptomLineEdit;
    QPushButton *m_addSymptomButton;
    QListWidget *m_symptomListWidget;
    QPushButton *m_clearSymptomsButton;
    
    // Chat Interface
    QGroupBox *m_chatGroupBox;
    ChatWidget *m_chatWidget;
    QLineEdit *m_chatInputLineEdit;
    QPushButton *m_sendButton;
    
    // Vital Signs
    QGroupBox *m_vitalSignsGroupBox;
    QLabel *m_bpLabel;
    QLabel *m_oxygenLabel;
    QLabel *m_temperatureLabel;
    QPushButton *m_measureVitalsButton;
    QPushButton *m_enterVitalsButton;
    
    // Analysis
    QGroupBox *m_analysisGroupBox;
    SymptomAnalysisWidget *m_symptomAnalysisWidget;
    DiagnosisResultWidget *m_diagnosisResultWidget;
    QProgressBar *m_analysisProgressBar;
    QLabel *m_analysisStatusLabel;
    
    // Controls
    QHBoxLayout *m_controlLayout;
    QPushButton *m_startAnalysisButton;
    QPushButton *m_resetButton;
    QPushButton *m_saveDiagnosisButton;
    QPushButton *m_exportReportButton;
    
    // Backend
    AISymptomAnalyzer *m_aiAnalyzer;
    DatabaseManager *m_databaseManager;
    HardwareDevice *m_hardwareDevice;
    
    // State
    int m_selectedPatientId;
    bool m_isAnalyzing;
    bool m_hasVitalSigns;
    VitalSigns m_currentVitals;
    std::vector<std::string> m_symptoms;
    DiagnosticResult m_currentDiagnosis;
    
    // Timers
    QTimer *m_analysisTimer;
    QTimer *m_typingTimer;
    
    // Animations
    QPropertyAnimation *m_thinkingAnimation;
    QParallelAnimationGroup *m_progressAnimation;
    
    // Helper methods
    void loadPatientList();
    void addSymptom(const QString& symptom);
    void removeSymptom(int index);
    void clearSymptoms();
    void updateSymptomList();
    void startChatSession();
    void processSymptoms();
    void updateAnalysisProgress(int progress);
    void displayResults();
    void enableControls(bool enabled);
    void showThinkingAnimation(bool show);
    void animateProgressStep();
    QString generateAIResponse(const QString& userMessage);
    void askFollowUpQuestion(const QString& question);
    void updatePatientInfo();
    bool validateInput();
    void resetForm();
    void showDiagnosticReport();
};

// Chat widget for AI interaction
class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWidget(QWidget *parent = nullptr);
    
    void addMessage(const QString& message, bool isUser = false);
    void addTypingIndicator();
    void removeTypingIndicator();
    void clearChat();

signals:
    void messageEntered(const QString& message);

private slots:
    void onSendMessage();

private:
    void setupUI();
    void scrollToBottom();
    
    QVBoxLayout *m_layout;
    QTextEdit *m_chatDisplay;
    QLineEdit *m_inputLineEdit;
    QPushButton *m_sendButton;
    
    bool m_isTyping;
};

// Widget for displaying symptom analysis
class SymptomAnalysisWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SymptomAnalysisWidget(QWidget *parent = nullptr);
    
    void setSymptoms(const std::vector<std::string>& symptoms);
    void addSymptom(const QString& symptom, int confidence);
    void clearAnalysis();

private:
    void setupUI();
    
    QVBoxLayout *m_layout;
    QListWidget *m_symptomListWidget;
    QLabel *m_summaryLabel;
};

// Widget for displaying diagnosis results
class DiagnosisResultWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DiagnosisResultWidget(QWidget *parent = nullptr);
    
    void setDiagnosisResult(const DiagnosticResult& result);
    void clearResults();

private:
    void setupUI();
    void updateDisplay();
    QString getUrgencyColor(const QString& urgency);
    
    QVBoxLayout *m_layout;
    QLabel *m_primaryConditionLabel;
    QLabel *m_confidenceLabel;
    QLabel *m_urgencyLabel;
    QLabel *m_actionLabel;
    QListWidget *m_secondaryConditionsList;
    QProgressBar *m_confidenceBar;
    
    DiagnosticResult m_result;
};

#endif // AISYMPTOMDIALOG_H
