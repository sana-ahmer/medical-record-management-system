#include<iostream>
#pragma once
#include"../header/HospitalStaff.hpp"

class Surgeon : public HospitalStaff{
    private:
        string specialisation;
        double preOpFee;
    public:
        Surgeon(string n, Date d, int i, string p, double s, string dep, string sp, double f);
        double calculateBillingRate() const override;
        void display() const override;
};