#include<iostream>
#pragma once
#include"../header/HospitalStaff.hpp"

class Nurse : public HospitalStaff{
    private:
        double hourlyCareFee;
        string assignedWard;
    public:
        Nurse(string n, Date d, int i, string p, double s, string dep, string aw, double f);
        double calculateBillingRate() const override;
        void display() const override;
};