#include<iostream>
#include"../header/SurgicalWard.hpp"

SurgicalWard::SurgicalWard(string n, int c, double r) : Ward(n, c, r) {}
bool SurgicalWard::isAcceptable(Patient* p){
    return p->isOperation();
}