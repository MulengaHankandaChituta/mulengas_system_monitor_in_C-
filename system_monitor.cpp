#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

#ifdef _WIN32
    #include <windows.h>
    #include <pdh.h>
    #include <sysinfoapi.h>
    #pragma comment(lib, "pdh.lib")
#else
    #include <fstream>
    #include <sstream>
    #include <sys/statvfs.h>
#endif

using namespace std;

// ====================== CPU USAGE ======================
#ifdef _WIN32
double getCPUUsage(PDH_HQUERY &cpuQuery, PDH_HCOUNTER &cpuTotal) {
    PDH_FMT_COUNTERVALUE counterVal;
    PdhCollectQueryData(cpuQuery);
    PdhGetFormattedCounterValue(cpuTotal, PDH_FMT_DOUBLE, NULL, &counterVal);
    return counterVal.doubleValue;
}
#else
float getCPUUsage() {
    ifstream statFile("/proc/stat");
    string line;
    getline(statFile, line);
    unsigned long long int user, nice, system, idle;
    string cpu;
    istringstream ss(line);
    ss >> cpu >> user >> nice >> system >> idle;
    static unsigned long long int prevTotal = 0, prevIdle = 0;

    unsigned long long int total = user + nice + system + idle;
    unsigned long long int totalDiff = total - prevTotal;
    unsigned long long int idleDiff = idle - prevIdle;

    prevTotal = total;
    prevIdle = idle;

    if (totalDiff == 0) return 0;
    return (float)(totalDiff - idleDiff) * 100 / totalDiff;
}
#endif

// ====================== MEMORY USAGE ======================
void getMemoryUsage() {
#ifdef _WIN32
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);

    DWORDLONG totalPhysMem = memInfo.ullTotalPhys / (1024 * 1024);
    DWORDLONG usedPhysMem = (memInfo.ullTotalPhys - memInfo.ullAvailPhys) / (1024 * 1024);
    cout << "Memory Usage: " << usedPhysMem << " MB / " << totalPhysMem << " MB" << endl;
#else
    ifstream meminfo("/proc/meminfo");
    string line;
    long totalMem = 0, freeMem = 0;
    while (getline(meminfo, line)) {
        if (line.find("MemTotal:") != string::npos)
            sscanf(line.c_str(), "MemTotal: %ld kB", &totalMem);
        if (line.find("MemAvailable:") != string::npos)
            sscanf(line.c_str(), "MemAvailable: %ld kB", &freeMem);
    }
    long usedMem = totalMem - freeMem;
    cout << "Memory Usage: " << usedMem / 1024 << " MB / " << totalMem / 1024 << " MB" << endl;
#endif
}

// ====================== DISK USAGE ======================
void getDiskUsage() {
#ifdef _WIN32
    ULARGE_INTEGER freeBytesAvailable, totalNumberOfBytes, totalNumberOfFreeBytes;
    if (GetDiskFreeSpaceEx("C:\\", &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes)) {
        long total = totalNumberOfBytes.QuadPart / (1024 * 1024);
        long used = (totalNumberOfBytes.QuadPart - totalNumberOfFreeBytes.QuadPart) / (1024 * 1024);
        cout << "Disk Usage (C:\\): " << used << " MB / " << total << " MB" << endl;
    }
#else
    struct statvfs stat;
    if (statvfs("/", &stat) != 0) {
        cout << "Disk Usage: Error retrieving disk usage" << endl;
        return;
    }
    long total = (stat.f_blocks * stat.f_frsize) / (1024 * 1024);
    long free = (stat.f_bfree * stat.f_frsize) / (1024 * 1024);
    long used = total - free;
    cout << "Disk Usage (/): " << used << " MB / " << total << " MB" << endl;
#endif
}

// ====================== MAIN MONITOR LOOP ======================
int main() {
#ifdef _WIN32
    PDH_HQUERY cpuQuery;
    PDH_HCOUNTER cpuTotal;
    PdhOpenQuery(NULL, NULL, &cpuQuery);
    PdhAddCounter(cpuQuery, TEXT("\\Processor(_Total)\\% Processor Time"), NULL, &cpuTotal);
#endif

    while (true) {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        cout << "===== SYSTEM PERFORMANCE =====" << endl;
        cout << fixed << setprecision(2);

#ifdef _WIN32
        cout << "CPU Usage: " << getCPUUsage(cpuQuery, cpuTotal) << "%" << endl;
#else
        cout << "CPU Usage: " << getCPUUsage() << "%" << endl;
#endif

        getMemoryUsage();
        getDiskUsage();

        this_thread::sleep_for(chrono::seconds(1));
    }

#ifdef _WIN32
    PdhCloseQuery(cpuQuery);
#endif

    return 0;
}