#include<iostream>
#include"../header/GeneralWard.hpp"

GeneralWard::GeneralWard(string n, int c, double r) : Ward(n, c, r) {}
bool GeneralWard::isAcceptable(Patient* p){
    return true;
}