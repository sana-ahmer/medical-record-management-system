#include<iostream>
#include"../header/ICU.hpp"

ICU::ICU(string n, int c, double r) : Ward(n, c, r) {}
bool ICU::isAcceptable(Patient* p){
    return p->getCritical();
}