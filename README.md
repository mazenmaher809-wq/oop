# Hospital Emergency Case Management System

A comprehensive C++ application for sorting and managing emergency cases in a hospital setting using Object-Oriented Programming, AI-powered symptom analysis, and database integration.

## Features

### Core Functionality
- **Patient Management**: Register, update, and track patient information
- **AI-Powered Symptom Analysis**: Intelligent diagnosis system with symptom questioning
- **Hardware Device Integration**: Simulate medical device readings (blood pressure, oxygen, temperature)
- **Advanced Triage System**: Multi-criteria patient sorting and prioritization
- **Database Operations**: Persistent storage with backup/restore capabilities
- **Real-time Queue Management**: Dynamic patient queue with priority-based sorting

### Key Components

#### 1. Patient Class (`Patient.h/cpp`)
- Patient demographics and medical information
- Vital signs tracking (BP, O2, Temperature)
- Symptom management with severity scoring
- Automatic priority score calculation
- Triage level assignment (Immediate, Urgent, Delayed, Minimal)

#### 2. Hardware Device Class (`HardwareDevice.h/cpp`)
- Simulated medical device connectivity
- Real-time vital signs measurement
- Abnormal condition simulation
- Device calibration and validation
- Connection management

#### 3. AI Symptom Analyzer (`AISymptomAnalyzer.h/cpp`)
- Medical condition database with keyword matching
- Interactive patient questioning system
- Diagnostic confidence scoring
- Urgency level determination
- Follow-up question generation

#### 4. Database Manager (`DatabaseManager.h/cpp`)
- File-based database system
- Patient CRUD operations
- Statistics and reporting
- CSV import/export functionality
- Backup and restore capabilities

#### 5. Emergency Sorter (`EmergencySorter.h/cpp`)
- Multi-criteria sorting algorithms
- Triage level management
- Code Blue and mass casualty handling
- Queue optimization
- Wait time calculations

## System Requirements

### Prerequisites
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.12 or higher
- Windows/Linux/macOS operating system

### Dependencies
- Standard C++ libraries only (no external dependencies)
- Filesystem support (C++17)

## Installation and Setup

### 1. Clone or Download
```bash
# If using git
git clone <repository-url>
cd emergency-case
```

### 2. Build the Application
```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build the project
cmake --build .

# On Windows with Visual Studio
cmake --build . --config Release
```

### 3. Run the Application
```bash
# Navigate to build directory
cd build

# Run the executable
./bin/emergency_system

# On Windows
.\bin\emergency_system.exe
```

## Usage Guide

### Main Menu Options

#### 1. Register New Patient
- Enter patient demographics (name, age, gender)
- Add symptoms with severity ratings (1-10)
- Automatic triage assignment and priority calculation
- Patient saved to database

#### 2. Measure Vital Signs
- Connect to hardware device or use simulation
- Measure blood pressure, oxygen level, temperature
- Option to update existing patient with new readings
- Real-time validation of measurements

#### 3. AI Symptom Analysis
- Analyze existing patients or perform interactive analysis
- AI asks targeted questions based on symptoms
- Provides diagnostic results with confidence scores
- Recommends urgency levels and actions

#### 4. View Patient Queue
- Display sorted patient queue by priority
- View by triage level categories
- Show waiting times and estimates
- Identify next patient for treatment

#### 5. Search Patient
- Search by patient ID or name
- View detailed patient information
- Access complete medical history

#### 6. Update Patient Information
- Add new symptoms
- Update vital signs
- Re-triage patient with new information
- Modify patient records

#### 7. Triage Operations
- Re-triage all patients with updated criteria
- Update individual patient triage
- Recalculate priority scores
- Identify overdue patients

#### 8. Statistics and Reports
- View department statistics
- Generate comprehensive reports
- Export data to CSV format
- Import patient data from CSV

#### 9. Database Operations
- View all patients in database
- Delete patient records
- Backup and restore database
- Database maintenance operations

#### 10. Emergency Operations
- Code Blue activation for critical patients
- Mass casualty incident management
- System optimization for current load
- View top priority patients

## Triage System

### Triage Levels
- **IMMEDIATE (Red)**: Life-threatening conditions requiring immediate attention
- **URGENT (Orange)**: Potentially life-threatening, urgent treatment needed
- **DELAYED (Yellow)**: Serious but stable, can wait for treatment
- **MINIMAL (Green)**: Minor injuries/illnesses, can wait extended time

### Priority Score Calculation
The system calculates priority scores based on:
- Age factors (elderly and infants get higher priority)
- Vital signs abnormalities
- Symptom severity ratings
- AI diagnosis confidence
- Triage level assignment

## AI Diagnostic System

### Medical Conditions Database
The AI system includes diagnoses for:
- Heart Attack
- Stroke
- Respiratory Distress
- Severe Bleeding
- Fractures
- High/Low Blood Pressure
- Fever/Hypothermia
- Minor Injuries

### Diagnostic Process
1. Symptom keyword extraction and matching
2. Vital signs correlation analysis
3. Confidence score calculation
4. Urgency level determination
5. Recommended action generation

## Hardware Device Simulation

### Supported Measurements
- **Blood Pressure**: Systolic/Diastolic (mmHg)
- **Oxygen Saturation**: SpO2 percentage
- **Body Temperature**: Celsius

### Simulation Modes
- Normal readings
- Hypertension simulation
- Hypotension simulation
- Hypoxia simulation
- Fever simulation
- Critical condition simulation

## Database Structure

### Data Files
- `patients.dat`: Patient records storage
- `stats.dat`: Department statistics
- `activity.log`: System activity log

### Data Format
Patient data is stored in a delimited format with:
- Patient demographics
- Vital signs readings
- Symptom information
- AI diagnosis results
- Triage and priority information

## Emergency Scenarios

### Code Blue Protocol
- Immediate prioritization of critical patients
- Enhanced sorting for life-threatening conditions
- Critical patient listing and alerts

### Mass Casualty Incident
- Optimized triage for high patient volume
- Focus on immediate life-threatening conditions
- Resource allocation planning

### System Optimization
- Dynamic criteria adjustment based on patient load
- Automatic priority recalculation
- Load-based sorting optimization

## Development and Architecture

### Object-Oriented Design
- Encapsulation of patient data and behavior
- Modular component architecture
- Separation of concerns (data, logic, UI)
- Extensible class hierarchy

### Design Patterns
- Strategy Pattern for sorting algorithms
- Factory Pattern for device simulation
- Observer Pattern for system events
- Singleton Pattern for database access

## Testing and Validation

### Test Cases
- Patient registration and management
- Vital signs measurement accuracy
- AI diagnostic accuracy
- Triage algorithm validation
- Database operation integrity

### Validation Metrics
- Priority calculation accuracy
- Triage assignment correctness
- Queue ordering consistency
- Data persistence reliability

## Future Enhancements

### Planned Features
- Real hardware device integration
- Machine learning model integration
- Web-based interface
- Mobile application support
- Multi-hospital network capability

### Technical Improvements
- SQL database integration
- REST API development
- Real-time synchronization
- Enhanced security features

## Troubleshooting

### Common Issues
1. **Build Errors**: Ensure C++17 support and CMake 3.12+
2. **Database Issues**: Check file permissions and disk space
3. **Device Connection**: Verify device simulation settings
4. **Performance**: Monitor database size and patient count

### Debug Mode
Compile with debug flags for detailed error information:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

## License

This project is developed for educational and demonstration purposes. Please ensure compliance with medical software regulations if used in clinical settings.

## Support

For technical support or questions about the system:
1. Check the troubleshooting section
2. Review the build requirements
3. Verify system compatibility
4. Consult the usage guide

---

**Note**: This is a simulation system for educational purposes. Always follow proper medical protocols and regulations in real healthcare environments.
