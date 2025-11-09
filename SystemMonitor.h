#ifndef SYSTEMMONITOR_H
#define SYSTEMMONITOR_H
#include <vector>
#include "Process.h"

class SystemMonitor
{

//purpose: Reads CPU and Memory data from the OS


//Data Members
// cpuUsage, memoryUsage, processList


//Methods
//update()
//getCPUusage()
//getMemoryUsage() 
public:
    SystemMonitor(); 
    void update(); 
    double getCPUUsage() const; 
    double getMemoryUsage() const; 
    void displayProcesses() const; 
    std::vector<Process> getProcesses() const;
    void clearProcesses(); 
    void sortByCPU();
    void sortByMemory();  
    void findProcess(const std::string &name) const;

    bool SystemMonitor::killProcess(int pid); 

private:
    double cpuUsage; 
    double memoryUsage;
    std::vector<Process> processes;

    double calculateCPUUsage(); 
    double calculateMemoryUsage(); 







};
#endif