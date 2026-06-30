#include<iostream>
#include<iomanip>
#include<vector>
#pragma once
#include"../header/Patient.hpp"
using namespace std;

class Ward {
    protected:
        string name;
        int capacity;
        Patient* admitted_patients;
        int patientCount;
        double w_rate;
    public:
        Ward(string n, int c, double r);
        virtual bool isAcceptable(Patient* p) = 0;
        bool addPatient(Patient* p);
        void removePatient(int p_id);
        int getCapacity();
        double getWardRate();
        double getOccupancy() const;
        int getPatientCount();
        bool operator <(const Ward& other) const;
        bool operator >(const Ward& other) const;
        bool operator ==(const Ward& other) const;
        virtual void display() const;
        virtual ~Ward();

};