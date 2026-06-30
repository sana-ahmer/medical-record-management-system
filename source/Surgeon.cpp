#include<iostream>
#include"../header/Surgeon.hpp"

Surgeon::Surgeon(string n, Date d, int i, string p, double s, string dep, string sp, double f) : HospitalStaff(n, d, i, p, s, dep) , specialisation(sp), preOpFee(f) {}
double Surgeon::calculateBillingRate() const {
    return preOpFee;
}
void Surgeon::display() const{
    HospitalStaff::display();
    cout<<"Role: Surgeon"<<endl;
    cout<<"Specialisation: "<<specialisation<<endl;
    cout<<"Operation Fee: PKR "<<preOpFee<<endl;
}