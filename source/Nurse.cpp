#include<iostream>
#include"../header/Nurse.hpp"

Nurse::Nurse(string n, Date d, int i, string p, double s, string dep, string aw, double f) : HospitalStaff(n, d, i, p, s, dep) , assignedWard(aw) , hourlyCareFee(f) {}
double Nurse::calculateBillingRate() const {
    return hourlyCareFee;
}
void Nurse::display() const{
    HospitalStaff::display();
    cout<<"Role: Nurse"<<endl;
    cout<<"Assigned Ward: "<<assignedWard<<endl;
    cout<<"Hourly care fee: PKR "<<hourlyCareFee<<endl;
}