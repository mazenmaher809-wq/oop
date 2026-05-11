#include "../include/VitalSignsDialog.h"
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QFileDialog>
#include <QtGui/QPainter>
#include <QtGui/QPen>
#include <QtGui/QBrush>
#include <QtGui/QFont>
#include <QtCore/QDateTime>
#include <algorithm>

using namespace std;

VitalSignsWidget::VitalSignsWidget(QWidget *parent)
    : QWidget(parent)
    , m_isActive(false)
    , m_isSimulation(false)
    , m_animationStep(0)
{
    setupUI();
    
    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, &QTimer::timeout, this, &VitalSignsWidget::animateUpdate);
}

void VitalSignsWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setSpacing(12);
    m_layout->setContentsMargins(16, 16, 16, 16);
    
    // Title
    QLabel *titleLabel = new QLabel("Vital Signs Monitor");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(titleLabel);
    
    // Blood Pressure
    QGroupBox *bpGroup = new QGroupBox("Blood Pressure");
    bpGroup->setProperty("class", "card");
    QHBoxLayout *bpLayout = new QHBoxLayout(bpGroup);
    
    m_bpLabel = new QLabel("BP:");
    m_bpSystolicLCD = new QLCDNumber();
    m_bpSystolicLCD->setDigitCount(3);
    m_bpSystolicLCD->setMinimumSize(60, 40);
    m_bpDiastolicLCD = new QLCDNumber();
    m_bpDiastolicLCD->setDigitCount(3);
    m_bpDiastolicLCD->setMinimumSize(60, 40);
    m_bpUnitLabel = new QLabel("mmHg");
    
    bpLayout->addWidget(m_bpLabel);
    bpLayout->addWidget(m_bpSystolicLCD);
    bpLayout->addWidget(new QLabel("/"));
    bpLayout->addWidget(m_bpDiastolicLCD);
    bpLayout->addWidget(m_bpUnitLabel);
    bpLayout->addStretch();
    
    m_layout->addWidget(bpGroup);
    
    // Oxygen Level
    QGroupBox *oxygenGroup = new QGroupBox("Oxygen Saturation");
    oxygenGroup->setProperty("class", "card");
    QHBoxLayout *oxygenLayout = new QHBoxLayout(oxygenGroup);
    
    m_oxygenLabel = new QLabel("SpO2:");
    m_oxygenLCD = new QLCDNumber();
    m_oxygenLCD->setDigitCount(3);
    m_oxygenLCD->setMinimumSize(60, 40);
    m_oxygenUnitLabel = new QLabel("%");
    
    oxygenLayout->addWidget(m_oxygenLabel);
    oxygenLayout->addWidget(m_oxygenLCD);
    oxygenLayout->addWidget(m_oxygenUnitLabel);
    oxygenLayout->addStretch();
    
    m_layout->addWidget(oxygenGroup);
    
    // Temperature
    QGroupBox *tempGroup = new QGroupBox("Temperature");
    tempGroup->setProperty("class", "card");
    QHBoxLayout *tempLayout = new QHBoxLayout(tempGroup);
    
    m_temperatureLabel = new QLabel("Temp:");
    m_temperatureLCD = new QLCDNumber();
    m_temperatureLCD->setDigitCount(4);
    m_temperatureLCD->setMinimumSize(80, 40);
    m_tempUnitLabel = new QLabel("°C");
    
    tempLayout->addWidget(m_temperatureLabel);
    tempLayout->addWidget(m_temperatureLCD);
    tempLayout->addWidget(m_tempUnitLabel);
    tempLayout->addStretch();
    
    m_layout->addWidget(tempGroup);
    
    // Heart Rate
    QGroupBox *hrGroup = new QGroupBox("Heart Rate");
    hrGroup->setProperty("class", "card");
    QHBoxLayout *hrLayout = new QHBoxLayout(hrGroup);
    
    m_heartRateLabel = new QLabel("HR:");
    m_heartRateLCD = new QLCDNumber();
    m_heartRateLCD->setDigitCount(3);
    m_heartRateLCD->setMinimumSize(60, 40);
    m_heartRateUnitLabel = new QLabel("bpm");
    
    hrLayout->addWidget(m_heartRateLabel);
    hrLayout->addWidget(m_heartRateLCD);
    hrLayout->addWidget(m_heartRateUnitLabel);
    hrLayout->addStretch();
    
    m_layout->addWidget(hrGroup);
    
    m_layout->addStretch();
    
    // Initialize display
    resetVitalSigns();
}

void VitalSignsWidget::updateVitalSigns(const VitalSigns& vitals)
{
    m_vitals = vitals;
    updateDisplay();
    checkForWarnings();
    
    emit vitalSignsChanged(vitals);
}

void VitalSignsWidget::setMeasurementActive(bool active)
{
    m_isActive = active;
    
    if (active) {
        m_animationTimer->start(100); // Animate every 100ms
    } else {
        m_animationTimer->stop();
    }
}

void VitalSignsWidget::setSimulationMode(bool simulation)
{
    m_isSimulation = simulation;
}

void VitalSignsWidget::animateUpdate()
{
    m_animationStep = (m_animationStep + 1) % 10;
    
    if (m_isActive) {
        // Subtle animation effect
        double variation = sin(m_animationStep * 0.628) * 0.5; // Small variation
        
        // Apply slight variations to simulate real measurements
        m_bpSystolicLCD->display(m_vitals.bloodPressureSystolic + variation);
        m_bpDiastolicLCD->display(m_vitals.bloodPressureDiastolic + variation);
        m_oxygenLCD->display(m_vitals.oxygenLevel + variation * 0.1);
        m_temperatureLCD->display(m_vitals.temperature + variation * 0.01);
    }
}

void VitalSignsWidget::updateDisplay()
{
    m_bpSystolicLCD->display(static_cast<int>(m_vitals.bloodPressureSystolic));
    m_bpDiastolicLCD->display(static_cast<int>(m_vitals.bloodPressureDiastolic));
    m_oxygenLCD->display(m_vitals.oxygenLevel);
    m_temperatureLCD->display(m_vitals.temperature);
    
    // Generate heart rate based on blood pressure (simplified calculation)
    int estimatedHR = 60 + (m_vitals.bloodPressureSystolic - 120) / 2;
    estimatedHR = qMax(40, qMin(180, estimatedHR)); // Clamp to realistic range
    m_heartRateLCD->display(estimatedHR);
}

void VitalSignsWidget::checkForWarnings()
{
    QStringList warnings;
    
    if (m_vitals.bloodPressureSystolic > 180 || m_vitals.bloodPressureSystolic < 90) {
        warnings << "Blood pressure abnormal";
    }
    
    if (m_vitals.oxygenLevel < 90) {
        warnings << "Low oxygen saturation";
    }
    
    if (m_vitals.temperature > 39.0 || m_vitals.temperature < 35.0) {
        warnings << "Temperature abnormal";
    }
    
    if (!warnings.isEmpty()) {
        emit warningTriggered(warnings.join(", "));
    }
}

void VitalSignsWidget::resetVitalSigns()
{
    m_vitals = {0, 0, 0, 0, time(nullptr)};
    updateDisplay();
}

VitalSignsChart::VitalSignsChart(QWidget *parent)
    : QWidget(parent)
    , m_maxDataPoints(50)
{
    setupUI();
    setMinimumSize(400, 200);
}

void VitalSignsChart::setupUI()
{
    m_chartType = "Blood Pressure";
    setStyleSheet("QWidget { background: #ffffff; border: 1px solid #e0e0e0; border-radius: 6px; }");
}

void VitalSignsChart::addDataPoint(const VitalSigns& vitals)
{
    m_dataPoints.append(vitals);
    
    if (m_dataPoints.size() > m_maxDataPoints) {
        m_dataPoints.removeFirst();
    }
    
    update();
}

void VitalSignsChart::clearChart()
{
    m_dataPoints.clear();
    update();
}

void VitalSignsChart::setChartType(const QString& type)
{
    m_chartType = type;
    update();
}

void VitalSignsChart::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    drawGrid(painter);
    drawAxes(painter);
    drawData(painter);
}

void VitalSignsChart::drawGrid(QPainter& painter)
{
    painter.setPen(QPen(QColor(240, 240, 240), 1));
    
    int width = this->width() - 2 * CHART_MARGIN;
    int height = this->height() - 2 * CHART_MARGIN;
    
    // Vertical lines
    for (int x = CHART_MARGIN; x <= width - CHART_MARGIN; x += GRID_SIZE) {
        painter.drawLine(x, CHART_MARGIN, x, height - CHART_MARGIN);
    }
    
    // Horizontal lines
    for (int y = CHART_MARGIN; y <= height - CHART_MARGIN; y += GRID_SIZE) {
        painter.drawLine(CHART_MARGIN, y, width - CHART_MARGIN, y);
    }
}

void VitalSignsChart::drawAxes(QPainter& painter)
{
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    
    int width = this->width() - 2 * CHART_MARGIN;
    int height = this->height() - 2 * CHART_MARGIN;
    
    // X-axis
    painter.drawLine(CHART_MARGIN, height - CHART_MARGIN, width - CHART_MARGIN, height - CHART_MARGIN);
    
    // Y-axis
    painter.drawLine(CHART_MARGIN, CHART_MARGIN, CHART_MARGIN, height - CHART_MARGIN);
    
    // Labels
    painter.setPen(QPen(QColor(50, 50, 50), 1));
    QFont font = painter.font();
    font.setPointSize(8);
    painter.setFont(font);
    
    painter.drawText(CHART_MARGIN - 15, height - CHART_MARGIN + 15, "0");
    painter.drawText(CHART_MARGIN - 15, CHART_MARGIN, "100");
}

void VitalSignsChart::drawData(QPainter& painter)
{
    if (m_dataPoints.isEmpty()) {
        return;
    }
    
    int width = this->width() - 2 * CHART_MARGIN;
    int height = this->height() - 2 * CHART_MARGIN;
    
    QPen pen;
    if (m_chartType == "Blood Pressure") {
        pen = QPen(QColor(255, 100, 100), 2); // Red for blood pressure
    } else if (m_chartType == "Oxygen") {
        pen = QPen(QColor(100, 100, 255), 2); // Blue for oxygen
    } else if (m_chartType == "Temperature") {
        pen = QPen(QColor(255, 200, 100), 2); // Orange for temperature
    } else {
        pen = QPen(QColor(100, 200, 100), 2); // Green for heart rate
    }
    
    painter.setPen(pen);
    
    // Draw data points and lines
    for (int i = 0; i < m_dataPoints.size(); ++i) {
        int x = CHART_MARGIN + (i * width) / qMax(1, m_maxDataPoints - 1);
        double value = 0;
        
        if (m_chartType == "Blood Pressure") {
            value = m_dataPoints[i].bloodPressureSystolic;
        } else if (m_chartType == "Oxygen") {
            value = m_dataPoints[i].oxygenLevel;
        } else if (m_chartType == "Temperature") {
            value = m_dataPoints[i].temperature * 10; // Scale for visibility
        }
        
        int y = height - CHART_MARGIN - (value * height) / 200; // Normalize to 0-200 range
        
        if (i > 0) {
            int prevX = CHART_MARGIN + ((i-1) * width) / qMax(1, m_maxDataPoints - 1);
            double prevValue = 0;
            
            if (m_chartType == "Blood Pressure") {
                prevValue = m_dataPoints[i-1].bloodPressureSystolic;
            } else if (m_chartType == "Oxygen") {
                prevValue = m_dataPoints[i-1].oxygenLevel;
            } else if (m_chartType == "Temperature") {
                prevValue = m_dataPoints[i-1].temperature * 10;
            }
            
            int prevY = height - CHART_MARGIN - (prevValue * height) / 200;
            painter.drawLine(prevX, prevY, x, y);
        }
        
        // Draw data point
        painter.setBrush(QBrush(pen.color()));
        painter.drawEllipse(x - 2, y - 2, 4, 4);
    }
}

// VitalSignsDialog implementation
VitalSignsDialog::VitalSignsDialog(HardwareDevice* device, DatabaseManager* dbManager, QWidget *parent)
    : QDialog(parent)
    , m_hardwareDevice(device)
    , m_databaseManager(dbManager)
    , m_isConnected(false)
    , m_isMeasuring(false)
    , m_isSimulating(false)
    , m_selectedPatientId(-1)
{
    setupUI();
    setupConnections();
    applyStyleSheet();
    
    resetVitalSigns();
    loadPatientList();
}

VitalSignsDialog::~VitalSignsDialog()
{
    // Widgets are automatically deleted by Qt's parent-child system
}

void VitalSignsDialog::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(12);
    m_mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // Title
    QLabel *titleLabel = new QLabel("Vital Signs Measurement");
    titleLabel->setProperty("class", "title");
    titleLabel->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(titleLabel);
    
    setupDeviceGroup();
    m_mainLayout->addWidget(m_deviceGroupBox);
    
    setupVitalSignsGroup();
    m_mainLayout->addWidget(m_vitalSignsGroupBox);
    
    setupPatientSelectionGroup();
    m_mainLayout->addWidget(m_patientSelectionGroupBox);
    
    setupSimulationGroup();
    m_mainLayout->addWidget(m_simulationGroupBox);
    
    setupControlGroup();
    m_mainLayout->addLayout(m_controlLayout);
    
    // Status and notes
    m_statusLabel = new QLabel("Ready to measure vital signs");
    m_statusLabel->setProperty("class", "subtitle");
    m_mainLayout->addWidget(m_statusLabel);
    
    m_timestampLabel = new QLabel();
    m_timestampLabel->setProperty("class", "subtitle");
    m_mainLayout->addWidget(m_timestampLabel);
    
    QLabel *notesLabel = new QLabel("Notes:");
    notesLabel->setProperty("class", "subtitle");
    m_mainLayout->addWidget(notesLabel);
    
    m_notesTextEdit = new QTextEdit();
    m_notesTextEdit->setMaximumHeight(80);
    m_notesTextEdit->setPlaceholderText("Enter any observations or notes about the measurement...");
    m_mainLayout->addWidget(m_notesTextEdit);
    
    setWindowTitle("Vital Signs Measurement");
    setWindowIcon(QIcon(":/icons/heart.png"));
    setModal(true);
    resize(900, 800);
    setMinimumSize(700, 600);
}

void VitalSignsDialog::setupDeviceGroup()
{
    m_deviceGroupBox = new QGroupBox("Device Status");
    m_deviceGroupBox->setProperty("class", "card");
    
    QGridLayout *deviceLayout = new QGridLayout(m_deviceGroupBox);
    deviceLayout->setSpacing(8);
    deviceLayout->setContentsMargins(12, 12, 12, 12);
    
    deviceLayout->addWidget(new QLabel("Device ID:"), 0, 0);
    m_deviceIdLabel = new QLabel("MED-DEVICE-001");
    deviceLayout->addWidget(m_deviceIdLabel, 0, 1);
    
    deviceLayout->addWidget(new QLabel("Status:"), 1, 0);
    m_deviceStatusLabel = new QLabel("Disconnected");
    m_deviceStatusLabel->setProperty("class", "critical");
    deviceLayout->addWidget(m_deviceStatusLabel, 1, 1);
    
    m_connectionProgressBar = new QProgressBar();
    m_connectionProgressBar->setRange(0, 100);
    m_connectionProgressBar->setValue(0);
    deviceLayout->addWidget(m_connectionProgressBar, 2, 0, 1, 2);
    
    QHBoxLayout *deviceButtonLayout = new QHBoxLayout();
    m_connectButton = new QPushButton("Connect");
    m_connectButton->setProperty("class", "primary");
    m_disconnectButton = new QPushButton("Disconnect");
    m_disconnectButton->setProperty("class", "secondary");
    m_disconnectButton->setEnabled(false);
    m_calibrateButton = new QPushButton("Calibrate");
    m_calibrateButton->setProperty("class", "secondary");
    m_calibrateButton->setEnabled(false);
    
    deviceButtonLayout->addWidget(m_connectButton);
    deviceButtonLayout->addWidget(m_disconnectButton);
    deviceButtonLayout->addWidget(m_calibrateButton);
    deviceButtonLayout->addStretch();
    
    deviceLayout->addLayout(deviceButtonLayout, 3, 0, 1, 2);
}

void VitalSignsDialog::setupVitalSignsGroup()
{
    m_vitalSignsGroupBox = new QGroupBox("Vital Signs");
    m_vitalSignsGroupBox->setProperty("class", "card");
    
    QVBoxLayout *vitalsLayout = new QVBoxLayout(m_vitalSignsGroupBox);
    vitalsLayout->setSpacing(12);
    vitalsLayout->setContentsMargins(12, 12, 12, 12);
    
    // Create vital signs widget
    m_vitalSignsWidget = new VitalSignsWidget();
    vitalsLayout->addWidget(m_vitalSignsWidget);
    
    // Create chart
    m_vitalSignsChart = new VitalSignsChart();
    vitalsLayout->addWidget(m_vitalSignsChart);
    
    // Individual displays (alternative view)
    QHBoxLayout *individualLayout = new QHBoxLayout();
    
    // Blood Pressure
    m_bloodPressureGroupBox = new QGroupBox("Blood Pressure");
    m_bloodPressureGroupBox->setProperty("class", "card");
    QVBoxLayout *bpLayout = new QVBoxLayout(m_bloodPressureGroupBox);
    
    QHBoxLayout *bpDisplayLayout = new QHBoxLayout();
    m_systolicLCD = new QLCDNumber();
    m_systolicLCD->setDigitCount(3);
    m_systolicLCD->setMinimumSize(60, 40);
    m_diastolicLCD = new QLCDNumber();
    m_diastolicLCD->setDigitCount(3);
    m_diastolicLCD->setMinimumSize(60, 40);
    m_bpUnitLabel = new QLabel("mmHg");
    
    bpDisplayLayout->addWidget(m_systolicLCD);
    bpDisplayLayout->addWidget(new QLabel("/"));
    bpDisplayLayout->addWidget(m_diastolicLCD);
    bpDisplayLayout->addWidget(m_bpUnitLabel);
    bpDisplayLayout->addStretch();
    
    m_bpNormalBar = new QProgressBar();
    m_bpNormalBar->setRange(0, 100);
    m_bpNormalBar->setValue(0);
    
    bpLayout->addLayout(bpDisplayLayout);
    bpLayout->addWidget(m_bpNormalBar);
    
    individualLayout->addWidget(m_bloodPressureGroupBox);
    
    // Oxygen Level
    m_oxygenGroupBox = new QGroupBox("Oxygen Saturation");
    m_oxygenGroupBox->setProperty("class", "card");
    QVBoxLayout *oxygenLayout = new QVBoxLayout(m_oxygenGroupBox);
    
    QHBoxLayout *oxygenDisplayLayout = new QHBoxLayout();
    m_oxygenLCD = new QLCDNumber();
    m_oxygenLCD->setDigitCount(3);
    m_oxygenLCD->setMinimumSize(60, 40);
    m_oxygenUnitLabel = new QLabel("%");
    
    oxygenDisplayLayout->addWidget(m_oxygenLCD);
    oxygenDisplayLayout->addWidget(m_oxygenUnitLabel);
    oxygenDisplayLayout->addStretch();
    
    m_oxygenNormalBar = new QProgressBar();
    m_oxygenNormalBar->setRange(0, 100);
    m_oxygenNormalBar->setValue(0);
    
    oxygenLayout->addLayout(oxygenDisplayLayout);
    oxygenLayout->addWidget(m_oxygenNormalBar);
    
    individualLayout->addWidget(m_oxygenGroupBox);
    
    // Temperature
    m_temperatureGroupBox = new QGroupBox("Temperature");
    m_temperatureGroupBox->setProperty("class", "card");
    QVBoxLayout *tempLayout = new QVBoxLayout(m_temperatureGroupBox);
    
    QHBoxLayout *tempDisplayLayout = new QHBoxLayout();
    m_temperatureLCD = new QLCDNumber();
    m_temperatureLCD->setDigitCount(4);
    m_temperatureLCD->setMinimumSize(80, 40);
    m_tempUnitLabel = new QLabel("°C");
    
    tempDisplayLayout->addWidget(m_temperatureLCD);
    tempDisplayLayout->addWidget(m_tempUnitLabel);
    tempDisplayLayout->addStretch();
    
    m_tempNormalBar = new QProgressBar();
    m_tempNormalBar->setRange(0, 100);
    m_tempNormalBar->setValue(0);
    
    tempLayout->addLayout(tempDisplayLayout);
    tempLayout->addWidget(m_tempNormalBar);
    
    individualLayout->addWidget(m_temperatureGroupBox);
    
    // Heart Rate
    m_heartRateGroupBox = new QGroupBox("Heart Rate");
    m_heartRateGroupBox->setProperty("class", "card");
    QVBoxLayout *hrLayout = new QVBoxLayout(m_heartRateGroupBox);
    
    QHBoxLayout *hrDisplayLayout = new QHBoxLayout();
    m_heartRateLCD = new QLCDNumber();
    m_heartRateLCD->setDigitCount(3);
    m_heartRateLCD->setMinimumSize(60, 40);
    m_heartRateUnitLabel = new QLabel("bpm");
    
    hrDisplayLayout->addWidget(m_heartRateLCD);
    hrDisplayLayout->addWidget(m_heartRateUnitLabel);
    hrDisplayLayout->addStretch();
    
    m_heartRateNormalBar = new QProgressBar();
    m_heartRateNormalBar->setRange(0, 100);
    m_heartRateNormalBar->setValue(0);
    
    hrLayout->addLayout(hrDisplayLayout);
    hrLayout->addWidget(m_heartRateNormalBar);
    
    individualLayout->addWidget(m_heartRateGroupBox);
    
    vitalsLayout->addLayout(individualLayout);
}

void VitalSignsDialog::setupPatientSelectionGroup()
{
    m_patientSelectionGroupBox = new QGroupBox("Patient Selection");
    m_patientSelectionGroupBox->setProperty("class", "card");
    
    QHBoxLayout *patientLayout = new QHBoxLayout(m_patientSelectionGroupBox);
    patientLayout->setSpacing(8);
    patientLayout->setContentsMargins(12, 12, 12, 12);
    
    patientLayout->addWidget(new QLabel("Select Patient:"));
    
    m_patientComboBox = new QComboBox();
    patientLayout->addWidget(m_patientComboBox);
    
    m_searchPatientButton = new QPushButton("Search");
    m_searchPatientButton->setProperty("class", "secondary");
    patientLayout->addWidget(m_searchPatientButton);
    
    patientLayout->addStretch();
    
    m_selectedPatientLabel = new QLabel("No patient selected");
    m_selectedPatientLabel->setProperty("class", "subtitle");
    patientLayout->addWidget(m_selectedPatientLabel);
}

void VitalSignsDialog::setupSimulationGroup()
{
    m_simulationGroupBox = new QGroupBox("Simulation Settings");
    m_simulationGroupBox->setProperty("class", "card");
    
    QGridLayout *simLayout = new QGridLayout(m_simulationGroupBox);
    simLayout->setSpacing(8);
    simLayout->setContentsMargins(12, 12, 12, 12);
    
    simLayout->addWidget(new QLabel("Simulation Type:"), 0, 0);
    m_simulationTypeComboBox = new QComboBox();
    m_simulationTypeComboBox->addItem("Normal Readings");
    m_simulationTypeComboBox->addItem("Hypertension");
    m_simulationTypeComboBox->addItem("Low Blood Pressure");
    m_simulationTypeComboBox->addItem("Low Oxygen");
    m_simulationTypeComboBox->addItem("Fever");
    m_simulationTypeComboBox->addItem("Critical Condition");
    simLayout->addWidget(m_simulationTypeComboBox, 0, 1);
    
    simLayout->addWidget(new QLabel("Variation:"), 1, 0);
    m_simulationVariationSlider = new QSlider(Qt::Horizontal);
    m_simulationVariationSlider->setRange(0, 20);
    m_simulationVariationSlider->setValue(5);
    simLayout->addWidget(m_simulationVariationSlider, 1, 1);
    
    m_variationLabel = new QLabel("5%");
    simLayout->addWidget(m_variationLabel, 1, 2);
    
    m_realTimeUpdateCheckBox = new QCheckBox("Real-time Updates");
    m_realTimeUpdateCheckBox->setChecked(true);
    simLayout->addWidget(m_realTimeUpdateCheckBox, 2, 0, 1, 2);
}

void VitalSignsDialog::setupControlGroup()
{
    m_controlLayout = new QHBoxLayout();
    m_controlLayout->setSpacing(8);
    
    m_startButton = new QPushButton("Start Measurement");
    m_startButton->setProperty("class", "primary");
    m_startButton->setEnabled(false);
    
    m_stopButton = new QPushButton("Stop Measurement");
    m_stopButton->setProperty("class", "secondary");
    m_stopButton->setEnabled(false);
    
    m_saveButton = new QPushButton("Save to Patient");
    m_saveButton->setProperty("class", "primary");
    m_saveButton->setEnabled(false);
    
    m_exportButton = new QPushButton("Export Data");
    m_exportButton->setProperty("class", "secondary");
    m_exportButton->setEnabled(false);
    
    m_resetButton = new QPushButton("Reset");
    m_resetButton->setProperty("class", "secondary");
    
    m_controlLayout->addWidget(m_startButton);
    m_controlLayout->addWidget(m_stopButton);
    m_controlLayout->addWidget(m_saveButton);
    m_controlLayout->addWidget(m_exportButton);
    m_controlLayout->addWidget(m_resetButton);
    m_controlLayout->addStretch();
}

void VitalSignsDialog::setupConnections()
{
    // Device controls
    connect(m_connectButton, &QPushButton::clicked, this, &VitalSignsDialog::connectToDevice);
    connect(m_disconnectButton, &QPushButton::clicked, this, &VitalSignsDialog::disconnectFromDevice);
    connect(m_calibrateButton, &QPushButton::clicked, [this]() {
        if (m_hardwareDevice->calibrateDevice()) {
            updateStatusMessage("Device calibrated successfully");
        } else {
            showWarning("Device calibration failed");
        }
    });
    
    // Measurement controls
    connect(m_startButton, &QPushButton::clicked, this, &VitalSignsDialog::startMeasurement);
    connect(m_stopButton, &QPushButton::clicked, this, &VitalSignsDialog::stopMeasurement);
    connect(m_saveButton, &QPushButton::clicked, this, &VitalSignsDialog::saveToPatient);
    connect(m_exportButton, &QPushButton::clicked, this, &VitalSignsDialog::exportData);
    connect(m_resetButton, &QPushButton::clicked, this, [this]() {
        resetVitalSigns();
        updateStatusMessage("Vital signs reset");
    });
    
    // Patient selection
    connect(m_patientComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &VitalSignsDialog::onPatientSelected);
    connect(m_searchPatientButton, &QPushButton::clicked, [this]() {
        // Could implement patient search dialog here
        updateStatusMessage("Patient search not implemented");
    });
    
    // Simulation controls
    connect(m_simulationTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &VitalSignsDialog::onSimulationTypeChanged);
    connect(m_simulationVariationSlider, &QSlider::valueChanged, [this](int value) {
        m_variationLabel->setText(QString("%1%").arg(value));
    });
    
    // Vital signs widget
    connect(m_vitalSignsWidget, &VitalSignsWidget::vitalSignsChanged,
            this, &VitalSignsDialog::updateVitalSigns);
    connect(m_vitalSignsWidget, &VitalSignsWidget::warningTriggered,
            this, &VitalSignsDialog::showWarning);
    
    // Timers
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &VitalSignsDialog::updateVitalSigns);
    
    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, &QTimer::timeout, this, &VitalSignsDialog::animatePulse);
    
    m_measurementTimer = new QTimer(this);
    connect(m_measurementTimer, &QTimer::timeout, this, &VitalSignsDialog::onMeasurementComplete);
}

void VitalSignsDialog::applyStyleSheet()
{
    // Additional styling if needed
}

void VitalSignsDialog::connectToDevice()
{
    updateStatusMessage("Connecting to device...");
    m_connectionProgressBar->setRange(0, 0); // Indeterminate progress
    
    // Simulate connection process
    QTimer::singleShot(1500, [this]() {
        if (m_hardwareDevice->connect()) {
            m_isConnected = true;
            updateDeviceStatus();
            updateStatusMessage("Device connected successfully");
            m_startButton->setEnabled(true);
            m_calibrateButton->setEnabled(true);
        } else {
            updateStatusMessage("Failed to connect to device");
            showWarning("Device connection failed. Please check connections.");
        }
        m_connectionProgressBar->setRange(0, 100);
        m_connectionProgressBar->setValue(100);
    });
}

void VitalSignsDialog::disconnectFromDevice()
{
    if (m_hardwareDevice->disconnect()) {
        m_isConnected = false;
        updateDeviceStatus();
        updateStatusMessage("Device disconnected");
        m_startButton->setEnabled(false);
        m_stopButton->setEnabled(false);
        
        if (m_isMeasuring) {
            stopMeasurement();
        }
    }
}

void VitalSignsDialog::startMeasurement()
{
    if (!m_isConnected && !m_isSimulating) {
        showWarning("Please connect to a device or enable simulation");
        return;
    }
    
    m_isMeasuring = true;
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_saveButton->setEnabled(false);
    m_exportButton->setEnabled(false);
    
    m_vitalSignsWidget->setMeasurementActive(true);
    
    if (m_isSimulating) {
        simulateMeasurement();
    } else {
        updateStatusMessage("Measuring vital signs...");
        animateMeasurementStart();
        
        // Simulate measurement time
        m_measurementTimer->start(3000); // 3 seconds measurement
    }
    
    if (m_realTimeUpdateCheckBox->isChecked()) {
        startRealTimeUpdates();
    }
}

void VitalSignsDialog::stopMeasurement()
{
    m_isMeasuring = false;
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_saveButton->setEnabled(true);
    m_exportButton->setEnabled(true);
    
    m_vitalSignsWidget->setMeasurementActive(false);
    m_measurementTimer->stop();
    stopRealTimeUpdates();
    
    updateStatusMessage("Measurement stopped");
    animateMeasurementComplete();
}

void VitalSignsDialog::simulateMeasurement()
{
    m_isSimulating = true;
    updateStatusMessage("Simulating vital signs...");
    
    // Start generating simulated data
    m_updateTimer->start(1000); // Update every second
}

void VitalSignsDialog::onMeasurementComplete()
{
    if (!m_isSimulating && m_hardwareDevice->isDeviceConnected()) {
        // Get actual measurement from device
        VitalSigns vitals = m_hardwareDevice->measureVitalSigns();
        m_currentVitals = vitals;
        m_vitalSignsWidget->updateVitalSigns(vitals);
        m_vitalSignsChart->addDataPoint(vitals);
        updateVitalSignsDisplay();
        
        updateStatusMessage("Measurement completed successfully");
        animateMeasurementComplete();
    }
}

void VitalSignsDialog::onDeviceStatusChanged()
{
    updateDeviceStatus();
}

void VitalSignsDialog::updateVitalSigns()
{
    if (m_isMeasuring) {
        if (m_isSimulating) {
            m_currentVitals = generateSimulatedVitals();
        } else if (m_hardwareDevice->isDeviceConnected()) {
            // Could implement real-time device reading here
            // For now, we'll use the last reading
        }
        
        m_vitalSignsWidget->updateVitalSigns(m_currentVitals);
        m_vitalSignsChart->addDataPoint(m_currentVitals);
        updateVitalSignsDisplay();
        
        // Update timestamp
        QDateTime now = QDateTime::currentDateTime();
        m_timestampLabel->setText(QString("Last updated: %1").arg(now.toString("hh:mm:ss")));
    }
}

void VitalSignsDialog::updateVitalSignsDisplay()
{
    // Update individual LCD displays
    m_systolicLCD->display(static_cast<int>(m_currentVitals.bloodPressureSystolic));
    m_diastolicLCD->display(static_cast<int>(m_currentVitals.bloodPressureDiastolic));
    m_oxygenLCD->display(m_currentVitals.oxygenLevel);
    m_temperatureLCD->display(m_currentVitals.temperature);
    
    // Generate heart rate
    int heartRate = 60 + (static_cast<int>(m_currentVitals.bloodPressureSystolic) - 120) / 2;
    heartRate = qMax(40, qMin(180, heartRate));
    m_heartRateLCD->display(heartRate);
    
    // Update normal range indicators
    updateNormalRangeIndicators();
}

void VitalSignsDialog::updateNormalRangeIndicators()
{
    // Blood pressure normal range (90-140 systolic, 60-90 diastolic)
    int bpScore = 0;
    if (m_currentVitals.bloodPressureSystolic >= 90 && m_currentVitals.bloodPressureSystolic <= 140) {
        bpScore += 50;
    }
    if (m_currentVitals.bloodPressureDiastolic >= 60 && m_currentVitals.bloodPressureDiastolic <= 90) {
        bpScore += 50;
    }
    m_bpNormalBar->setValue(bpScore);
    
    // Oxygen normal range (95-100%)
    int oxygenScore = static_cast<int>((m_currentVitals.oxygenLevel - 90) * 2); // Scale to 0-10, then to 0-100
    oxygenScore = qMax(0, qMin(100, oxygenScore));
    m_oxygenNormalBar->setValue(oxygenScore);
    
    // Temperature normal range (36.5-37.5°C)
    int tempScore = static_cast<int>((m_currentVitals.temperature - 35.0) * 20); // Scale to 0-100
    tempScore = qMax(0, qMin(100, tempScore));
    m_tempNormalBar->setValue(tempScore);
    
    // Heart rate normal range (60-100 bpm)
    int hrScore = 0;
    if (heartRate >= 60 && heartRate <= 100) {
        hrScore = 100;
    } else if (heartRate >= 50 && heartRate <= 110) {
        hrScore = 80;
    } else if (heartRate >= 40 && heartRate <= 120) {
        hrScore = 60;
    } else {
        hrScore = 40;
    }
    m_heartRateNormalBar->setValue(hrScore);
}

void VitalSignsDialog::saveToPatient()
{
    if (m_selectedPatientId == -1) {
        showWarning("Please select a patient first");
        return;
    }
    
    try {
        Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
        if (patient.getPatientId() != -1) {
            patient.setVitalSigns(m_currentVitals);
            
            // Add notes if provided
            QString notes = m_notesTextEdit->toPlainText().trimmed();
            if (!notes.isEmpty()) {
                patient.addSymptom(notes.toStdString(), 3); // Add as moderate severity symptom
            }
            
            if (m_databaseManager->updatePatient(patient)) {
                updateStatusMessage(QString("Vital signs saved to patient %1").arg(patient.getName().c_str()));
                QMessageBox::information(this, "Success", "Vital signs saved successfully!");
            } else {
                showWarning("Failed to save vital signs to patient");
            }
        }
    } catch (const std::exception& e) {
        showWarning(QString("Error saving vital signs: %1").arg(e.what()));
    }
}

void VitalSignsDialog::exportData()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Export Vital Signs", 
                                                   QString("vitals_%1.csv").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
                                                   "CSV Files (*.csv)");
    
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            stream << "Timestamp,Systolic,Diastolic,Oxygen,Heart Rate,Temperature\n";
            stream << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << ","
                   << m_currentVitals.bloodPressureSystolic << ","
                   << m_currentVitals.bloodPressureDiastolic << ","
                   << m_currentVitals.oxygenLevel << ","
                   << (60 + (static_cast<int>(m_currentVitals.bloodPressureSystolic) - 120) / 2) << ","
                   << m_currentVitals.temperature << "\n";
            file.close();
            
            updateStatusMessage(QString("Data exported to %1").arg(fileName));
            QMessageBox::information(this, "Export Complete", "Vital signs data exported successfully!");
        } else {
            showWarning("Failed to export data");
        }
    }
}

void VitalSignsDialog::onPatientSelected()
{
    int index = m_patientComboBox->currentIndex();
    if (index > 0) { // Index 0 is "No Selection"
        // Get patient ID from combo box item data
        QVariant patientData = m_patientComboBox->itemData(index);
        m_selectedPatientId = patientData.toInt();
        
        Patient patient = m_databaseManager->loadPatient(m_selectedPatientId);
        if (patient.getPatientId() != -1) {
            m_selectedPatientLabel->setText(QString("Selected: %1 (ID: %2)")
                                          .arg(QString::fromStdString(patient.getName()))
                                          .arg(patient.getPatientId()));
        }
    } else {
        m_selectedPatientId = -1;
        m_selectedPatientLabel->setText("No patient selected");
    }
}

void VitalSignsDialog::onSimulationTypeChanged()
{
    // Update simulation based on selected type
    if (m_isSimulating && m_isMeasuring) {
        // Generate new vitals based on simulation type
        m_currentVitals = generateSimulatedVitals();
        m_vitalSignsWidget->updateVitalSigns(m_currentVitals);
    }
}

VitalSigns VitalSignsDialog::generateSimulatedVitals()
{
    QString type = m_simulationTypeComboBox->currentText();
    int variation = m_simulationVariationSlider->value();
    
    std::string condition = "normal";
    if (type == "Hypertension") {
        condition = "hypertension";
    } else if (type == "Low Blood Pressure") {
        condition = "hypotension";
    } else if (type == "Low Oxygen") {
        condition = "hypoxia";
    } else if (type == "Fever") {
        condition = "fever";
    } else if (type == "Critical Condition") {
        condition = "critical";
    }
    
    VitalSigns vitals = m_hardwareDevice->simulateAbnormalVitalSigns(condition);
    
    // Add variation
    if (variation > 0) {
        double varFactor = 1.0 + (variation / 100.0) * 0.1; // ±10% variation
        vitals.bloodPressureSystolic *= varFactor;
        vitals.bloodPressureDiastolic *= varFactor;
        vitals.oxygenLevel *= varFactor;
        vitals.temperature *= varFactor;
    }
    
    return vitals;
}

void VitalSignsDialog::loadPatientList()
{
    m_patientComboBox->clear();
    m_patientComboBox->addItem("No Selection");
    
    std::vector<Patient> patients = m_databaseManager->loadAllPatients();
    for (const auto& patient : patients) {
        QString displayText = QString("%1 (ID: %2)")
                             .arg(QString::fromStdString(patient.getName()))
                             .arg(patient.getPatientId());
        m_patientComboBox->addItem(displayText, QVariant(patient.getPatientId()));
    }
}

void VitalSignsDialog::resetVitalSigns()
{
    m_currentVitals = {0, 0, 0, 0, time(nullptr)};
    m_vitalSignsWidget->updateVitalSigns(m_currentVitals);
    updateVitalSignsDisplay();
    m_vitalSignsChart->clearChart();
    m_notesTextEdit->clear();
}

void VitalSignsDialog::updateDeviceStatus()
{
    if (m_isConnected) {
        m_deviceStatusLabel->setText("Connected");
        m_deviceStatusLabel->setProperty("class", "minimal");
        m_connectButton->setEnabled(false);
        m_disconnectButton->setEnabled(true);
        m_calibrateButton->setEnabled(true);
    } else {
        m_deviceStatusLabel->setText("Disconnected");
        m_deviceStatusLabel->setProperty("class", "critical");
        m_connectButton->setEnabled(true);
        m_disconnectButton->setEnabled(false);
        m_calibrateButton->setEnabled(false);
    }
}

void VitalSignsDialog::showWarning(const QString& message)
{
    updateStatusMessage(message);
    animateWarningEffect();
}

void VitalSignsDialog::updateStatusMessage(const QString& message)
{
    m_statusLabel->setText(message);
}

void VitalSignsDialog::animateMeasurementStart()
{
    // Animate the start of measurement
    animatePulseEffect();
}

void VitalSignsDialog::animateMeasurementComplete()
{
    // Animate completion of measurement
    // Could add a green flash or checkmark animation
}

void VitalSignsDialog::animatePulse()
{
    // Pulse animation for active measurement
    if (m_isMeasuring) {
        animatePulseEffect();
    }
}

void VitalSignsDialog::animatePulseEffect()
{
    // Create a subtle pulsing effect
    QPropertyAnimation *animation = new QPropertyAnimation(m_vitalSignsWidget, "geometry");
    animation->setDuration(500);
    animation->setStartValue(m_vitalSignsWidget->geometry());
    animation->setEndValue(m_vitalSignsWidget->geometry().adjusted(-2, -2, 2, 2));
    animation->setLoopCount(2); // Pulse twice
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void VitalSignsDialog::animateWarningEffect()
{
    // Create a warning animation (red flash)
    QPropertyAnimation *animation = new QPropertyAnimation(this, "windowOpacity");
    animation->setDuration(200);
    animation->setStartValue(1.0);
    animation->setEndValue(0.8);
    animation->setLoopCount(3); // Flash 3 times
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void VitalSignsDialog::startRealTimeUpdates()
{
    if (m_realTimeUpdateCheckBox->isChecked()) {
        m_updateTimer->start(1000); // Update every second
    }
}

void VitalSignsDialog::stopRealTimeUpdates()
{
    m_updateTimer->stop();
}
