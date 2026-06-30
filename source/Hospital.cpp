#include<iostream>
#include<vector>
#include<algorithm>
#include"../header/Hospital.hpp"
using namespace std;

Hospital::Hospital(){}

void Hospital::admit(const Patient& p){
    currentPatients.push_back(Patient(p));
}

Billing Hospital::discharge(int p_id){
    for (auto it = currentPatients.begin(); it != currentPatients.end(); ++it) {
        if (it->getID() == p_id) {
            Billing b = it->generateBill();
            archivePatients.push_back(move(*it));
            currentPatients.erase(it);
            return b;
        }
    }
    return Billing(0.0);
}

void Hospital::dischargeWithExactBill(int p_id, double amount){
    for (int i=0; i < currentPatients.size(); i++){
        if (currentPatients[i].getID() == p_id){
            Patient p = currentPatients[i];
            p.discharge(Date(20,4,2026));
            p.setFinalBill(amount);
            currentPatients.erase(currentPatients.begin() + i);
            archivePatients.push_back(p);
            return;
        }
    }
}

bool Hospital::isAdmitted(int id){
    for (auto& p : currentPatients){
        if (p.getID() == id) return true;
    }
    return false;
}

bool Hospital::isArchived(int id){
    for (auto& p : archivePatients){
        if (p.getID() == id) return true;
    }
    return false;
}

vector<Patient> Hospital::filterPatients(function<bool(const Patient&)> predicate) const{
    vector<Patient> returnVector;
    for (auto& p : currentPatients){
        if (predicate(p)) returnVector.push_back(p);
    }
    return returnVector;
}

vector<Patient> Hospital::sortPatients(function<bool(Patient&, Patient&)> comp) const{
    vector<Patient> returnVector = currentPatients;
    sort(returnVector.begin(), returnVector.end(), comp);
    return returnVector;
}

vector<HospitalStaff*> Hospital::filterStaff(vector<HospitalStaff>& employees, function<bool(const HospitalStaff&)> predicate){
    vector<HospitalStaff*> returnVector;
    for (auto& s : employees){
        if (predicate(s)) returnVector.push_back(&s);
    }
    return returnVector;
}

double Hospital::wardRevenue(const string& wardName){
    double revenue = 0.0;
    for (auto p : archivePatients) {
        if (p.getWard() == wardName)
            revenue += (p.generateBill()).getTotalBill();
    }
    return revenue;
}

vector<Patient> Hospital::patientsTreatedBy(string& staffMem){
    vector<Patient> returnVector;
    for (auto& p : archivePatients) {
        if (p.hasBeenTreatedBy(staffMem))
            returnVector.push_back(p);
    }
    return returnVector;
}

Hospital::~Hospital(){}
