#include<iostream>
#pragma once
using namespace std;

class Treatment{
    private:
        string name;
        double cost;
        string staffName;
    public:
        Treatment();
        Treatment(string n, double c, string sn);
        double getCost();
        string getStaffName();
};