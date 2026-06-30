#include<iostream>
#pragma once
#include"../header/HospitalStaff.hpp"

class GeneralPractitioner : public HospitalStaff{
    private:
        double hourlyConsultFee;
    public:
        GeneralPractitioner(string n, Date d, int i, string p, double s, string dep, double f);
        double calculateBillingRate() const override;
        void display() const override;
};