#include<iostream>
#include"../header/GeneralPractitioner.hpp"
#include"../header/HospitalStaff.hpp"


GeneralPractitioner::GeneralPractitioner(string n, Date d, int i, string p, double s, string dep, double f) : HospitalStaff(n, d, i, p, s, dep) , hourlyConsultFee(f) {}
double GeneralPractitioner::calculateBillingRate() const {
    return hourlyConsultFee;
}
void GeneralPractitioner::display() const{
    HospitalStaff::display();
    cout<<"Role: General Practitioner\n";
    cout<<"Hourly Consultation Fee: PKR "<<hourlyConsultFee<<endl;
}

