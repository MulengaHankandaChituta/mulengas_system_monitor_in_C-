# mulengas_C++_system_monitor

**mulengas_C++_system_monitor** is a lightweight, cross-platform system performance monitor written in C++.  
It displays **CPU, RAM, and Disk usage** in real-time directly in the terminal. This project works on both **Windows** and **Linux**, with an easy-to-extend architecture for future metrics.

## Features

**CPU Usage**: Displays percentage of CPU being used.
**RAM Usage**: Shows used vs total RAM in MB.
**Real-time Monitoring**: Updates every second.
**Cross-platform**: Works on **Windows** and **Linux**.
**Terminal-based Dashboard**: Lightweight, no GUI required.

## Requirements

**C++11** or later compiler
**Linux**: g++ or clang++
**Windows**: Visual Studio, MinGW, or similar

> Note: On Windows, CPU monitoring uses the **PDH Library** (`pdh.lib`).

## Installation & Build Instructions

### Linux
1. Open a terminal session in the project folder
2. Compile the code

```
g++ -std=c++ src/system_monitor.cpp -o system_monitor ./system_monitor
```
## Windows(Visual studio)
1. Open Visual Studio and create a new C++ Console Project
2. Add system_monitor.cpp to the project
3. Make sure the project links to pdh.lib (for CPU usage).
4. Build and run the project

## Windows(MinGW)
1. Open a command prompt in the project folder
2. Compile using

```
g++ -std=c++  src/system_monitor.cpp -ldph -o system_monitor.exe
```
3. Run the monitor
'''
system_monitor.exe
```

## Usage
1. The program runs in the terminal and uodates every second
2. Displays

==== SYSTEM PERFORMANCE ====
CPU usage: xx.xx%
RAM Usage: xxxx MB / xxxx MB
Disk Usage (/  or C:\): xxxx MB / xxxx MB

3. Press ctrl + C to exit

## Future Extensions
1. Network monitoring(upload/download speeds)
2. GPU usage(using vendor APIs like NVIDIA NVML)
3. Temperature sensors(Linux: /sys/class/thermal, Windows:WMI)

## Directory Structure

mulengas_C++_system_monitor/
├── src/
│   └── system_monitor.cpp        # Main source code
├── README.md             # Project documentation
└── .gitignore            # Ignores binaries and build files

## License

This project is licensed under the MIT License.
You are free to use, modify, and distribute this project.

Author

Mulenga Chituta

GitHub: https://github.com/MulengaHankandaChituta

LinkedIn: https://linkedin.com/in/mulengachituta