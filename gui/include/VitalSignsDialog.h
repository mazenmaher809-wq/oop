#ifndef VITALSIGNSDIALOG_H
#define VITALSIGNSDIALOG_H

#include <QtWidgets/QDialog>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLCDNumber>

using namespace std;
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSlider>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QTextEdit>
#include <QtCore/QTimer>
#include <QtCore/QPropertyAnimation>

#include "../include/Patient.h"
#include "../include/HardwareDevice.h"
#include "../include/DatabaseManager.h"

class VitalSignsWidget;
class VitalSignsChart;

class VitalSignsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VitalSignsDialog(HardwareDevice* device, DatabaseManager* dbManager, QWidget *parent = nullptr);
    ~VitalSignsDialog();

private slots:
    void connectToDevice();
    void disconnectFromDevice();
    void startMeasurement();
    void stopMeasurement();
    void simulateMeasurement();
    void onMeasurementComplete();
    void onDeviceStatusChanged();
    void updateVitalSigns();
    void saveToPatient();
    void exportData();
    void onPatientSelected();
    void onSimulationTypeChanged();
    
    // Real-time updates
    void updateBloodPressure(double systolic, double diastolic);
    void updateOxygenLevel(double oxygen);
    void updateTemperature(double temp);
    void updateHeartRate(int rate);
    
    // Animation callbacks
    void animateMeasurement();
    void animatePulse();
    void animateWarning();

private:
    void setupUI();
    void setupDeviceGroup();
    void setupVitalSignsGroup();
    void setupPatientSelectionGroup();
    void setupControlGroup();
    void setupConnections();
    void applyStyleSheet();
    
    // UI Components
    QVBoxLayout *m_mainLayout;
    
    // Device Section
    QGroupBox *m_deviceGroupBox;
    QLabel *m_deviceStatusLabel;
    QLabel *m_deviceIdLabel;
    QPushButton *m_connectButton;
    QPushButton *m_disconnectButton;
    QPushButton *m_calibrateButton;
    QProgressBar *m_connectionProgressBar;
    
    // Vital Signs Display
    QGroupBox *m_vitalSignsGroupBox;
    VitalSignsWidget *m_vitalSignsWidget;
    VitalSignsChart *m_vitalSignsChart;
    
    // Individual vital sign displays
    QGroupBox *m_bloodPressureGroupBox;
    QLCDNumber *m_systolicLCD;
    QLCDNumber *m_diastolicLCD;
    QLabel *m_bpUnitLabel;
    QProgressBar *m_bpNormalBar;
    
    QGroupBox *m_oxygenGroupBox;
    QLCDNumber *m_oxygenLCD;
    QLabel *m_oxygenUnitLabel;
    QProgressBar *m_oxygenNormalBar;
    
    QGroupBox *m_temperatureGroupBox;
    QLCDNumber *m_temperatureLCD;
    QLabel *m_tempUnitLabel;
    QProgressBar *m_tempNormalBar;
    
    QGroupBox *m_heartRateGroupBox;
    QLCDNumber *m_heartRateLCD;
    QLabel *m_heartRateUnitLabel;
    QProgressBar *m_heartRateNormalBar;
    
    // Patient Selection
    QGroupBox *m_patientSelectionGroupBox;
    QComboBox *m_patientComboBox;
    QPushButton *m_searchPatientButton;
    QLabel *m_selectedPatientLabel;
    
    // Simulation Controls
    QGroupBox *m_simulationGroupBox;
    QComboBox *m_simulationTypeComboBox;
    QSlider *m_simulationVariationSlider;
    QLabel *m_variationLabel;
    QCheckBox *m_realTimeUpdateCheckBox;
    
    // Control Buttons
    QHBoxLayout *m_controlLayout;
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QPushButton *m_saveButton;
    QPushButton *m_exportButton;
    QPushButton *m_resetButton;
    
    // Status
    QLabel *m_statusLabel;
    QLabel *m_timestampLabel;
    QTextEdit *m_notesTextEdit;
    
    // Backend
    HardwareDevice *m_hardwareDevice;
    DatabaseManager *m_databaseManager;
    
    // Timers
    QTimer *m_updateTimer;
    QTimer *m_animationTimer;
    QTimer *m_measurementTimer;
    
    // State
    bool m_isConnected;
    bool m_isMeasuring;
    bool m_isSimulating;
    VitalSigns m_currentVitals;
    int m_selectedPatientId;
    
    // Animations
    QPropertyAnimation *m_pulseAnimation;
    QPropertyAnimation *m_warningAnimation;
    
    // Helper methods
    void updateDeviceStatus();
    void updateVitalSignsDisplay();
    void loadPatientList();
    void resetVitalSigns();
    void validateVitalSigns();
    void showWarning(const QString& message);
    void showNormalRange();
    void animatePulseEffect();
    void animateWarningEffect();
    void startRealTimeUpdates();
    void stopRealTimeUpdates();
    VitalSigns generateSimulatedVitals();
    bool areVitalSignsNormal();
    QString getVitalSignsStatus();
    void updateStatusMessage(const QString& message);
    void animateMeasurementStart();
    void animateMeasurementComplete();
};

// Custom widget for displaying vital signs
class VitalSignsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VitalSignsWidget(QWidget *parent = nullptr);
    
    void updateVitalSigns(const VitalSigns& vitals);
    void setMeasurementActive(bool active);
    void setSimulationMode(bool simulation);

signals:
    void vitalSignsChanged(const VitalSigns& vitals);
    void warningTriggered(const QString& message);

private slots:
    void animateUpdate();

private:
    void setupUI();
    void updateDisplay();
    void checkForWarnings();
    
    QVBoxLayout *m_layout;
    QLCDNumber *m_bpSystolicLCD;
    QLCDNumber *m_bpDiastolicLCD;
    QLCDNumber *m_oxygenLCD;
    QLCDNumber *m_temperatureLCD;
    QLCDNumber *m_heartRateLCD;
    
    QLabel *m_bpLabel;
    QLabel *m_oxygenLabel;
    QLabel *m_temperatureLabel;
    QLabel *m_heartRateLabel;
    
    VitalSigns m_vitals;
    bool m_isActive;
    bool m_isSimulation;
    
    QTimer *m_animationTimer;
    int m_animationStep;
};

// Simple chart widget for vital signs trends
class VitalSignsChart : public QWidget
{
    Q_OBJECT

public:
    explicit VitalSignsChart(QWidget *parent = nullptr);
    
    void addDataPoint(const VitalSigns& vitals);
    void clearChart();
    void setChartType(const QString& type);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void drawGrid(QPainter& painter);
    void drawData(QPainter& painter);
    void drawAxes(QPainter& painter);
    
    QList<VitalSigns> m_dataPoints;
    QString m_chartType;
    int m_maxDataPoints;
    
    static const int CHART_MARGIN = 20;
    static const int GRID_SIZE = 40;
};

#endif // VITALSIGNSDIALOG_H
