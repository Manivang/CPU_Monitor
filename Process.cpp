
#include "Process.h"
#include <iostream>

Process::Process(int pid, const std::string& name, double cpu, double mem) : pid(pid), name(name), cpuUsage(cpu), memoryUsage(mem)
{

 

}


int Process:: getPID() const{
    return pid; 


}
//Gets Program Name
std::string Process:: getName() const{
    return name; 
    
}
//Of that process
double Process:: getCPUUsage() const{

    return cpuUsage; 
}


//Of that process
double Process:: getMemoryUsage() const{
    return memoryUsage; 

}

void Process:: getProcess() const{

 std::cout << "PID: " << getPID()
                      << " | Name: " << getName()
                      << " | CPU: " << getCPUUsage()
                      << "% | Memory: " << getMemoryUsage()
                      << " MB\n";
    
}
void Process::update(double newCPU, double newMem){
    
      cpuUsage = newCPU; 
      memoryUsage = newMem; 

}


