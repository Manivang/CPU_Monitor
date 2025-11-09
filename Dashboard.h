
#ifndef DASHBOARD_H
#define DASHBOARD_H
#include "SystemMonitor.h"
class Dashboard {

//The interface of the data
//Data Members System Monitor
// Run()
// Render() 

public:
    Dashboard(); 
    void run(); 
    void render();
    void setRefreshrate(int ms); 

private:
    SystemMonitor monitor; 

};
#endif