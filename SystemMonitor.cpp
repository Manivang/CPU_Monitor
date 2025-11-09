#include "Process.h"
#include "SystemMonitor.h"
#include "cstdlib"
#include "ctime"
#include <iostream>
#include <sstream>
#include <cstdio>
#include <algorithm>





    SystemMonitor::SystemMonitor(){

        cpuUsage = 0.0; 
        memoryUsage = 0.0; 

        srand(static_cast<unsigned int>(time(nullptr)));


    }
    void SystemMonitor::update(){

        processes.clear(); 
        cpuUsage  = 0; 
        memoryUsage =0;
        
        FILE * pipe = _popen("powershell -Command \"Get-Process | Select-Object Id,ProcessName,CPU,WorkingSet | ConvertTo-Csv -NoTypeInformation\"",
    "r");

        if (pipe == nullptr){
            std::cerr<< "Failed to open PowerShell pip\n";
        }


        char buffer [512]; 
        bool skipHeader = true; 

        while (fgets(buffer, sizeof(buffer), pipe)){

            std::string line(buffer); 

            if(skipHeader){
                skipHeader = false; 
            }
            std::stringstream ss(line); 

            std::string pidStr, name, cpuStr,  memStr;

            getline(ss, pidStr, ',');
            getline(ss, name, ','); 
            getline(ss, cpuStr, ',');
            getline(ss, memStr, ',');

            //Lambda function that erases all chars that are " (It uses the remove function that returns an iterator to a shifted string with " at the end
            auto strip = [](std::string&s)  {
                s.erase(remove(s.begin(), s.end(), '\"'), s.end());
            };

            strip(pidStr);
            strip(name);
            strip(cpuStr);
            strip(memStr);

            if(pidStr.empty() || name.empty()) continue; 

            try{
                //  converts the infomation to #'s if they're not empty
                int pid  =  std::stoi(pidStr);
                double cpu = cpuStr.empty() ? 0.0 : std::stod(cpuStr);
                double memMB = memStr.empty() ? 0.0 : std::stod(memStr);
                
                processes.emplace_back(pid, name , cpu, memMB);

                cpuUsage+= cpu;
                memoryUsage += memMB;

            }

            catch (...){

                continue; 
            }

        }
    _pclose(pipe);
    }

    
    void SystemMonitor::sortByCPU() {
        bool compare = [](const Process &a, Process &b){
            return a.getCPUUsage()> b.getCPUUsage(); 
        };

        std::sort(processes.begin(), processes.end(), compare); 
    }

    void SystemMonitor::sortByMemory(){
        bool compare = [](const Process &a, Process &b){
            return a.getMemoryUsage()> b.getMemoryUsage(); 
        };   
            
        std::sort(processes.begin(), processes.end()); 
    }

    void SystemMonitor::findProcess(const std::string& name) const{


        for (const Process &p : processes){
            if(p.getName().find(name) != std::string::npos);
        }
        
    }
    double SystemMonitor::getCPUUsage() const{
        
        FILE* pipe = _popen("powershell -Command \"Get-Counter '\\Processor(_Total)\\% Processor Time' | Select -ExpandProperty CounterSamples | Select -ExpandProperty CookedValue\"", "r");

        if(pipe == nullptr) return 0.0; 

       

        double value = 0.0; 

        fscanf(pipe, "%lf", &value);

        _pclose(pipe);
        
        return value; 


    }


    
    double SystemMonitor:: getMemoryUsage() const{

        FILE* pipe = _popen( "powershell -Command \"Get-CimInstance Win32_OperatingSystem | Select-Object @{Name='Used';Expression={(($_.TotalVisibleMemorySize - $_.FreePhysicalMemory)/1MB)}}, @{Name='Total';Expression={($_.TotalVisibleMemorySize/1MB)}} | ConvertTo-Csv -NoTypeInformation\"", "r");



        if(pipe == nullptr) return 0.0; 

        char buffer[256];

        fgets(buffer, sizeof(buffer), pipe);
        //Actual data now
        fgets(buffer, sizeof(buffer), pipe); 

        std::stringstream ss(buffer);

        std::string usedStr, totalStr; 

        getline(ss, usedStr, ',');
        getline(ss, totalStr, ',');

        usedStr.erase(remove(usedStr.begin(), usedStr.end(), "\""), usedStr.end());
        
        totalStr.erase(remove(totalStr.begin(), totalStr.end(), "\""), totalStr.end());

        _pclose(pipe);

        return (std::stod(usedStr) / std::stod(totalStr));
        



    }

    bool SystemMonitor::killProcess(int pid) {



    
    std::string command = "powershell -Command \"Stop-Process -Id " + std::to_string(pid) + " -Force\"";
    

    int result = system(command.c_str());


    if(!result){
        auto removeProcess = [pid](const Process&p){
        return p.getPID() == pid; 
        };

        processes.erase(std::remove_if(processes.begin(), processes.end(), removeProcess), processes.end());


    }

    return result == 0; // return true if successful


}
    std::vector<Process> SystemMonitor::getProcesses() const{

        return processes; 

    }
    void SystemMonitor:: clearProcesses(){


        processes.clear(); 


    }
    
    double SystemMonitor::calculateCPUUsage() {
        return static_cast<double>(rand() % 100); // random 0–99%
    }

    // Simulate Memory usage calculation
    double SystemMonitor::calculateMemoryUsage() {
        return static_cast<double>(rand() % 100); // random 0–99%
    }