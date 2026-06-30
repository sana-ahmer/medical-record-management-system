#include<iostream>
#include"../header/Treatment.hpp"
#include"../header/Billing.hpp"
#include"../header/Patient.hpp"


Billing::Billing(Patient& p) : totalBill(0) {
    for(int i = 0; i < p.getTreatmentCount(); i++) {
        totalBill += p.getTreatmentAt(i).getCost();
    }
    totalBill += p.getDaysAdmitted() * p.getWardRate() + 500;
}

Billing::Billing(double t) : totalBill(t) {}

bool Billing::operator ==(const Billing& other){
    return totalBill == other.totalBill;
}
bool Billing::operator <(const Billing& other){
    return totalBill < other.totalBill;
}
Billing Billing::operator +(Billing& other) const{
    return Billing(this->totalBill + other.getTotalBill());
}
double Billing::getTotalBill(){
    return totalBill;
}
ostream& operator <<(ostream& os,Billing& item){
    os << "Total Bill: PKR "<< item.getTotalBill();
    return os;
}