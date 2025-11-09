
#include <iostream>
#include "SystemMonitor.h"
#include <vector>
#include <thread> 


int main() {
    SystemMonitor monitor;

 
        system("cls"); // clears the console on Windows
        monitor.update();

        std::cout << "Total CPU Usage: " << monitor.getCPUUsage() << "%\n";
        std::cout << "Total Memory Usage: " << monitor.getMemoryUsage() << " MB\n";
        std::cout << "---------------------------------------------\n";

        std::vector<Process> processes = monitor.getProcesses();
        for (const auto& p : processes) {
            p.getProcess();
        }

    

    return 0;
}