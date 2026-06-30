#pragma once
#include<iostream>
#include"../header/Patient.hpp"
#include"../header/Billing.hpp"
#include"../header/HospitalStaff.hpp"
#include<vector>
#include<functional>
using namespace std;

class Hospital{
    private:
        vector<Patient> currentPatients;
        vector<Patient> archivePatients;
    public:
        Hospital();
        void admit(const Patient& p);
        Billing discharge(int p_id);
        void dischargeWithExactBill(int p_id, double amount);
        bool isAdmitted(int id);
        bool isArchived(int id);
        vector<Patient> filterPatients(function<bool(const Patient&)> predicate) const;
        vector<Patient> sortPatients(function<bool(Patient&, Patient&)> comp) const;
        vector<HospitalStaff*> filterStaff(vector<HospitalStaff>& employees, function<bool(const HospitalStaff&)> predicate);
        double wardRevenue(const string& wardName);
        vector<Patient> patientsTreatedBy(string& staffMem);
        ~Hospital();
};
