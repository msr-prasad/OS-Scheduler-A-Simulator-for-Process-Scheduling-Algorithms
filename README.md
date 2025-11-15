# 🚀 Enhanced CPU Scheduling Simulator

A comprehensive, feature-rich CPU scheduling algorithm simulator with a modern, colorful interface and advanced functionality.

## ✨ Features

### 🎨 **Visual Enhancements**
- **Colorful Interface**: Beautiful colored text and borders
- **Emoji Icons**: Intuitive visual indicators for each feature
- **Professional Layout**: Clean, organized menu structure
- **Screen Clearing**: Smooth transitions between menus

### 🔒 **Enhanced Input Validation**
- **Range Checking**: Input validation with min/max bounds
- **Type Safety**: Robust handling of invalid inputs
- **User-Friendly Errors**: Clear error messages with retry prompts
- **Input Logging**: All user inputs are logged for debugging

### 📊 **Advanced Output Options**
- **Simple Mode**: Basic results display
- **Detailed Mode**: Comprehensive results with performance metrics
- **Gantt Charts**: Visual representation of process execution
- **Performance Metrics**: CPU utilization, throughput, and more

### 💾 **File I/O Support**
- **Save Results**: Export results to CSV files
- **Load Processes**: Import process data from files
- **Auto-naming**: Timestamped file names
- **CSV Format**: Compatible with Excel and other tools

### ⚙️ **Configuration Options**
- **Color Toggle**: Enable/disable colors
- **Animation Settings**: Control visual effects
- **Default Values**: Customizable time quantum
- **Output Format**: Choose between simple and detailed
- **Log File**: Customizable logging destination

### 📝 **Comprehensive Logging**
- **Activity Tracking**: Log all user actions
- **Timestamped Entries**: Precise timing of events
- **Error Logging**: Track and debug issues
- **Performance Monitoring**: Monitor algorithm execution

### 🔄 **Algorithm Support**
1. **First Come First Serve (FCFS)**
2. **Shortest Job First (Non-preemptive)**
3. **Shortest Job First (Preemptive / SRTF)**
4. **Round Robin (RR)**
5. **Priority Scheduling**

## 🚀 Getting Started

### **Prerequisites**
- Windows 10/11
- MinGW-w64 or Visual Studio compiler
- C++17 support

### **Compilation**

#### **Option 1: Using the batch file (Recommended)**
```bash
compile.bat
```

#### **Option 2: Using g++ directly**
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o cpu_scheduler_enhanced.exe src/main.cpp
```

#### **Option 3: Using Make (if available)**
```bash
make
make run
```

### **Running the Program**
```bash
cpu_scheduler_enhanced.exe
```

## 📖 Usage Guide

### **Main Menu Options**
1. **📊 FCFS** - First Come First Serve algorithm
2. **⚡ SJF Non-preemptive** - Shortest Job First without preemption
3. **🔄 SJF Preemptive** - Shortest Job First with preemption
4. **⏱️ Round Robin** - Round Robin with time quantum
5. **🎯 Priority Scheduling** - Priority-based scheduling
6. **⚙️ Settings** - Configure program options
7. **📁 Load/Save** - File I/O operations
8. **📈 Compare** - Algorithm comparison (coming soon)
9. **🚪 Exit** - Close the program

### **Settings Configuration**
- **Colors**: Toggle colorful interface
- **Animations**: Enable/disable visual effects
- **Time Quantum**: Set default RR quantum value
- **Output Format**: Choose simple or detailed results
- **Log File**: Customize logging destination

### **Input Guidelines**
- **Process Count**: 1-20 processes
- **Arrival Time**: 0-100 time units
- **Burst Time**: 1-100 time units
- **Priority**: 1-10 (lower = higher priority)
- **Time Quantum**: 1-10 time units

## 📊 Sample Output

### **Detailed Results Mode**
```
============================================================
DETAILED RESULTS
============================================================

PID     Name    AT      BT      CT      TAT     WT
------------------------------------------------------------
1       P1      0       6       6       6       0
2       P2      2       4       10      8       4
3       P3      4       2       12      8       6

--------------------------------------------------
PERFORMANCE METRICS:
--------------------------------------------------
Total Burst Time: 12 units
Average Waiting Time: 3.33 units
Average Turnaround Time: 7.33 units
CPU Utilization: 100.0%
Throughput: 0.25 processes/unit time
```

### **Gantt Chart**
```
================================================================================
GANTT CHART - FCFS
================================================================================
Time:    0   2   4   6   8  10  12
         |   |   |   |   |   |   |
P1       ███ ███ ███ ███ ███ ███
P2               ███ ███ ███ ███
P3                   ███ ███
```

## 🔧 Advanced Features

### **Logging System**
- Automatic log file creation (`scheduler.log`)
- Timestamped entries for all activities
- User input validation logging
- Algorithm execution tracking

### **File Operations**
- **Save**: Export results with auto-generated filenames
- **Load**: Import process data from CSV files
- **Format**: Standard CSV with headers
- **Compatibility**: Works with Excel, Google Sheets, etc.

### **Performance Metrics**
- **Waiting Time**: Average and individual process waiting times
- **Turnaround Time**: Process completion metrics
- **CPU Utilization**: Percentage of CPU usage
- **Throughput**: Processes completed per time unit

## 🐛 Troubleshooting

### **Common Issues**

#### **Compilation Errors**
- Ensure C++17 support: `g++ --version`
- Check MinGW installation
- Verify file paths and permissions

#### **Runtime Issues**
- Check log file (`scheduler.log`) for errors
- Verify input ranges (1-20 processes, 0-100 time units)
- Ensure Windows compatibility

#### **Display Issues**
- Colors may not work in some terminals
- Use Settings menu to disable colors if needed
- Check Windows console settings

### **Performance Tips**
- Use simple mode for large process sets
- Disable animations for faster execution
- Monitor log file size for long sessions

## 🔮 Future Enhancements

### **Planned Features**
- **Algorithm Comparison**: Side-by-side performance analysis
- **Real-time Visualization**: Dynamic Gantt chart updates
- **Process Categories**: System, interactive, batch processes
- **Multi-level Queues**: Advanced scheduling strategies
- **Performance Graphs**: Chart-based result visualization
- **Export Options**: PDF, HTML, and other formats

### **User Requests**
- **Custom Algorithms**: User-defined scheduling logic
- **Batch Processing**: Multiple test case execution
- **Network Support**: Multi-user collaboration
- **Mobile App**: Cross-platform compatibility

## 📝 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Contributions are welcome! Please feel free to submit issues, feature requests, or pull requests.

## 📞 Support

For support or questions:
- Check the log file for detailed error information
- Review the troubleshooting section
- Create an issue with detailed problem description

---

**Made with ❤️ for Operating Systems students and enthusiasts**
