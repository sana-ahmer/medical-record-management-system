#include<iostream>
#pragma once
#include<vector>
#include"../header/Person.hpp"
#include"../header/Treatment.hpp"
class Billing;

class Patient : public Person{
    private:
        string diagnosis;
        Date admissionDate;
        Date dischargedDate;
        string assignedWard;
        Treatment* treatmentList;
        int daysAdmitted;
        double wardRate;
        double finalBill;
        bool setBill;
        int treatmentCount;
        int listCapacity;
        bool isDischarged = false;
        bool isCritical;
        bool scheduledOpration;
    public:
        Patient();
        Patient(string n, Date d, int id, string p, string di, Date ad, string w,  double wr=0.0, bool c=false, bool hop=false, int da=0);
        Patient(const Patient& other); //copy constructor
        Patient(Patient&& other) noexcept; //move constructor
        Patient& operator =(const Patient& other); //copy assignment
        void addTreatment(Treatment t);
        void discharge(Date dischargeDate);
        void display() const override;
        bool getCritical() const;
        bool isOperation();
        bool getDischarged();
        void setCritical();
        void setOperation();
        void setFinalBill(double b);
        void setWardRate(double wr);
        int getTreatmentCount();
        int getDaysAdmitted() const;
        double getWardRate() const;
        string getWard() const;
        Treatment getTreatmentAt(int index);
        Treatment* getTreatments();
        bool hasBeenTreatedBy(string staffMember);
        Billing generateBill();
        Billing generateExactBill(double exactAmount);
        ~Patient(); //destructor
};