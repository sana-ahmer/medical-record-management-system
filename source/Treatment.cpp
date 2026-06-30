#include<iostream>
#include"../header/Patient.hpp"

Treatment::Treatment(){}

Treatment::Treatment(string n, double c, string sn) : name(n), cost(c), staffName(sn){}

double Treatment::getCost(){
    return cost;
}

string Treatment::getStaffName(){
    return staffName;
}