#include<iostream>
#pragma once
#include"../header/Person.hpp"

class HospitalStaff : public Person{
    protected:
        double salary;
        string department;
    public:
        HospitalStaff(string n, Date d, int i, string p, double s, string dep);
        virtual double calculateBillingRate() const = 0;
        virtual void display() const;
        virtual ~HospitalStaff();
};  