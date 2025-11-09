#ifndef PROCESS_H
#define PROCESS_H
#include <string>
class Process{

    public:
        Process(int pid, const std::string& name, double cpu, double mem); 


        int getPID() const;
        std::string getName() const; //Gets Program Name
        double getCPUUsage() const; //Of that process
        double getMemoryUsage() const; //Of that process

        void getProcess() const; 
        void update(double newCPU, double newMem); 

        private:
            int pid; 
            std::string name; 
            double cpuUsage; 
            double memoryUsage;








}; 
#endif