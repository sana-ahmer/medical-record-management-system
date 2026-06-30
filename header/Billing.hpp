#include<iostream>
#pragma once
#include"../header/Patient.hpp"
using namespace std;
class Patient;

class Billing{
    private:
        double totalBill;
    public:
        Billing(Patient& p);
        Billing(double t);
        double getTotalBill();
        bool operator ==(const Billing& other);
        Billing operator +(Billing& other) const;
        bool operator <(const Billing& other);
        friend ostream& operator <<(ostream& os, Billing& other);
};