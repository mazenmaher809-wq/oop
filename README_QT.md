# Emergency Management System - Qt GUI Version

A comprehensive hospital emergency case management system with a modern, smooth Qt GUI interface. This version provides a user-friendly graphical interface for all the powerful backend functionality including AI-powered triage, patient management, and real-time monitoring.

## 🎨 GUI Features

### Modern, Soft Interface Design
- **Smooth Animations**: Subtle transitions and animations for all interactions
- **Professional Color Scheme**: Medical-themed colors with soft gradients
- **Responsive Layout**: Adapts to different screen sizes and resolutions
- **Intuitive Navigation**: Clean menu system and toolbar for easy access
- **Real-time Updates**: Live status indicators and progress animations

### Key GUI Components

#### 1. Main Dashboard
- **Patient Queue Display**: Real-time sorted patient list with color-coded triage levels
- **Statistics Panel**: Live department statistics and capacity indicators
- **Quick Actions Panel**: One-click access to common tasks
- **Status Bar**: Real-time system status and patient count
- **Menu System**: Comprehensive menu with keyboard shortcuts

#### 2. Patient Registration Dialog
- **Smooth Form Interface**: Clean input fields with validation
- **Symptom Management**: Dynamic symptom addition with severity sliders
- **Real-time Validation**: Instant feedback on required fields
- **Progress Indicators**: Visual feedback during registration
- **Auto-completion**: Smart suggestions for common symptoms

#### 3. Vital Signs Measurement Dialog
- **Medical Device Simulation**: Realistic device connection interface
- **Live Monitoring**: Real-time vital signs display with animations
- **Chart Visualization**: Trend charts for vital signs over time
- **Multiple Views**: LCD displays, progress bars, and chart options
- **Simulation Modes**: Various medical condition simulations

#### 4. AI Symptom Analysis Dialog
- **Chat Interface**: Conversational AI assistant for symptom analysis
- **Progressive Questioning**: Smart follow-up questions based on symptoms
- **Visual Analysis**: Symptom breakdown with confidence levels
- **Diagnostic Results**: Clear display of AI recommendations
- **Export Functionality**: Save analysis reports

#### 5. Additional Features
- **Patient Search**: Advanced search and filtering capabilities
- **Statistics Dashboard**: Comprehensive reporting and analytics
- **Emergency Operations**: Code Blue and mass casualty handling
- **Database Management**: Backup, restore, and maintenance tools

## 🛠️ Installation and Setup

### Prerequisites

#### Required Software
1. **Qt6** (version 6.2 or higher)
   - Download from: https://www.qt.io/download
   - Ensure Qt6 is added to your system PATH
   - Install Qt6 Core, Widgets, and GUI modules

2. **CMake** (version 3.12 or higher)
   - Download from: https://cmake.org/download/
   - Add CMake to your system PATH

3. **C++17 Compatible Compiler**
   - Windows: Visual Studio 2019 or later
   - Linux: GCC 7+ or Clang 5+
   - macOS: Xcode 10+ with C++17 support

#### Optional Dependencies
- **Git** (for source control)
- **Qt Creator** (for development, optional)

### Building the Application

#### Windows
```batch
# Clone or download the project
# Navigate to the project directory

# Run the build script
build_qt.bat

# Or build manually:
mkdir build_qt
cd build_qt
cmake -f ../CMakeLists_qt.txt ..
cmake --build . --config Release

# Run the application
cd bin
emergency_system_gui.exe
```

#### Linux/macOS
```bash
# Clone or download the project
# Navigate to the project directory

# Make build script executable
chmod +x build_qt.sh

# Run the build script
./build_qt.sh

# Or build manually:
mkdir build_qt
cd build_qt
cmake -f ../CMakeLists_qt.txt ..
cmake --build . --config Release

# Run the application
cd bin
./emergency_system_gui
```

### Troubleshooting Build Issues

#### Common Problems and Solutions

1. **CMake cannot find Qt6**
   ```
   ERROR: CMake configuration failed
   ```
   **Solution**: 
   - Ensure Qt6 is installed and in your PATH
   - Set Qt6_DIR environment variable to Qt6 installation path
   - Use Qt Creator's CMake integration

2. **Missing Qt6 components**
   ```
   Could NOT find Qt6 (missing: Core Widgets)
   ```
   **Solution**:
   - Install Qt6 Core and Widgets modules
   - Verify Qt6 installation includes all required components

3. **Compiler errors**
   ```
   error: 'QtWidgets/QWidget' file not found
   ```
   **Solution**:
   - Ensure C++17 support is enabled
   - Check compiler compatibility with Qt6
   - Verify all Qt6 headers are accessible

4. **Linking errors**
   ```
   undefined reference to `Qt6::Widgets`
   ```
   **Solution**:
   - Ensure Qt6 libraries are linked correctly
   - Check CMakeLists.txt for proper Qt6 component linking
   - Verify Qt6 installation integrity

## 🎯 Using the Qt GUI Application

### First Launch
1. Run `emergency_system_gui.exe` (Windows) or `emergency_system_gui` (Linux/macOS)
2. The application will initialize the database automatically
3. The main dashboard will appear with the patient queue and statistics

### Main Workflow

#### 1. Registering a New Patient
- Click **"Register Patient"** button or use **Ctrl+N**
- Fill in patient information (name, age, gender are required)
- Add symptoms using the symptom input field
- Adjust severity levels using the sliders
- Click **"Register Patient"** to save

#### 2. Measuring Vital Signs
- Click **"Measure Vitals"** button or use **Ctrl+M**
- Connect to simulated hardware device
- Select simulation type (normal, hypertension, etc.)
- Start measurement and watch real-time updates
- Save vital signs to selected patient

#### 3. AI Symptom Analysis
- Click **"AI Analysis"** button or use **Ctrl+A**
- Select existing patient or analyze symptoms independently
- Chat with AI assistant about symptoms
- Review diagnostic results and recommendations
- Save or export the analysis report

#### 4. Managing Patient Queue
- View real-time patient queue in main dashboard
- Patients are automatically sorted by priority
- Color-coded triage levels (Red=Critical, Orange=Urgent, etc.)
- Double-click any patient to view detailed information
- Use refresh button to update queue status

#### 5. Emergency Operations
- Click **"Emergency Operations"** for critical situations
- **Code Blue**: Immediate prioritization of critical patients
- **Mass Casualty**: Optimized triage for multiple patients
- **System Optimization**: Automatic adjustment based on load

### Keyboard Shortcuts
- **Ctrl+N**: Register New Patient
- **Ctrl+F**: Search Patient
- **Ctrl+M**: Measure Vitals
- **Ctrl+A**: AI Analysis
- **Ctrl+E**: Emergency Operations
- **Ctrl+S**: Statistics
- **Ctrl+Q**: Exit Application

## 🎨 GUI Customization

### Styling
The application uses a comprehensive Qt stylesheet for consistent theming:
- **Colors**: Medical-themed blues and greens with soft gradients
- **Fonts**: Clean, readable fonts with proper sizing
- **Animations**: Smooth transitions and hover effects
- **Icons**: Medical-themed icon set for intuitive navigation

### Customization Options
- Modify `gui/resources/styles/style.qss` for visual changes
- Update `gui/resources/resources.qrc` for new icons
- Adjust window sizes in UI files for different displays
- Customize color schemes in the stylesheet

## 📊 Advanced Features

### Real-time Monitoring
- Live patient queue updates every 5 seconds
- Real-time vital signs monitoring with animations
- Dynamic capacity indicators and system load displays
- Automatic status updates and notifications

### Data Visualization
- Interactive charts for vital signs trends
- Progress bars for normal range indicators
- Color-coded triage level displays
- Statistical dashboards with live updates

### Export and Reporting
- Export patient data to CSV format
- Generate AI analysis reports
- Database backup and restore functionality
- Statistical reports with filtering options

## 🔧 Development Information

### Project Structure
```
emergency case/
├── gui/                          # Qt GUI components
│   ├── include/                  # Header files
│   ├── src/                      # Source files
│   ├── ui/                       # UI files (.ui)
│   └── resources/               # Resources (styles, icons)
├── include/                      # Backend headers
├── src/                          # Backend source
├── database/                     # Data storage
├── CMakeLists_qt.txt            # Qt build configuration
├── build_qt.bat/sh              # Build scripts
└── README_QT.md                  # This file
```

### Architecture
- **Backend**: Original C++ classes (Patient, DatabaseManager, etc.)
- **GUI Layer**: Qt widgets and dialogs
- **Integration**: Seamless connection between GUI and backend
- **Styling**: Comprehensive Qt stylesheet system

### Adding New Features
1. Create new dialog classes in `gui/include/` and `gui/src/`
2. Add UI files in `gui/ui/`
3. Update `CMakeLists_qt.txt` with new files
4. Integrate with existing backend classes
5. Add menu items and toolbar buttons as needed

## 🚀 Performance and Optimization

### GUI Performance
- Optimized widget updates and repaints
- Efficient data loading and display
- Smooth animations with proper timing
- Memory-efficient resource management

### Backend Integration
- Minimal overhead between GUI and backend
- Efficient database operations
- Optimized sorting algorithms
- Real-time updates without blocking UI

## 🔒 Security and Privacy

### Data Protection
- Local database storage (no cloud dependencies)
- Secure patient data handling
- Proper input validation and sanitization
- Error handling without data exposure

### Best Practices
- Regular database backups recommended
- Secure storage of sensitive information
- Proper user access controls
- HIPAA compliance considerations for medical use

## 📞 Support and Troubleshooting

### Common GUI Issues
1. **Application won't start**: Check Qt6 installation and PATH
2. **Missing icons**: Verify resource files are properly included
3. **Styling issues**: Ensure stylesheet is loaded correctly
4. **Performance problems**: Check system resources and database size

### Getting Help
- Review build logs for specific error messages
- Check Qt installation and compatibility
- Verify all prerequisites are installed
- Test with a clean build directory

---

## 🎉 Conclusion

The Qt GUI version of the Emergency Management System provides a professional, modern interface for hospital emergency case management. With smooth animations, intuitive workflows, and comprehensive features, it offers an exceptional user experience for medical professionals managing emergency patients.

The soft, smooth design prioritizes usability while maintaining the powerful backend functionality for accurate triage, AI-powered analysis, and efficient patient management.

**Note**: This system is designed for educational and demonstration purposes. Ensure compliance with medical software regulations and patient privacy laws for any clinical use.
