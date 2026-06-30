#include<iostream>
#include"../header/Patient.hpp"
#include"../header/Person.hpp"
#include"../header/Treatment.hpp"
#include"../header/Billing.hpp"

Patient::Patient() : treatmentCount(0), listCapacity(0),treatmentList(nullptr), isCritical(false),scheduledOpration(false), daysAdmitted(0),wardRate(0), finalBill(0), setBill(false),isDischarged(false) {}

Patient::Patient(string n, Date d, int id, string p, string di, Date ad, string w,  double wr, bool c, bool hop, int da) : Person(n, d, id, p) , diagnosis(di), admissionDate(ad), assignedWard(w), daysAdmitted(da), wardRate(wr), isCritical(c), treatmentCount(0), scheduledOpration(hop), finalBill(0), setBill(false) {
    listCapacity = 100;
    treatmentList = new Treatment[100];
}

void Patient::setCritical(){
    isCritical = true;
}

void Patient::setOperation(){
    scheduledOpration = true;
}
void Patient::setWardRate(double wr){
    wardRate = wr;
}

Patient::Patient(const Patient& other) : Person(other){
    diagnosis = other.diagnosis;
    admissionDate = other.admissionDate;
    assignedWard = other.assignedWard;
    isCritical = other.isCritical;
    scheduledOpration = other.scheduledOpration;
    daysAdmitted = other.daysAdmitted;
    wardRate = other.wardRate;
    treatmentCount = other.treatmentCount;
    listCapacity = other.listCapacity;
    finalBill = other.finalBill;
    setBill = other.setBill;
    if (listCapacity <= 0) listCapacity = 100;
    isDischarged = other.isDischarged;
    dischargedDate = other.dischargedDate;
    treatmentList = new Treatment[other.listCapacity];
    for (int i=0; i<other.treatmentCount; i++){
        treatmentList[i] = other.treatmentList[i];
    }
}

Patient::Patient(Patient&& other) noexcept : Person(move(other)){
    diagnosis = other.diagnosis;
    admissionDate = other.admissionDate;
    assignedWard = other.assignedWard;
    isCritical = other.isCritical;
    scheduledOpration = other.scheduledOpration;
    treatmentCount = other.treatmentCount;
    treatmentList = other.treatmentList;
    daysAdmitted = other.daysAdmitted;
    wardRate = other.wardRate;
    listCapacity = other.listCapacity;
    finalBill = other.finalBill;
    setBill = other.setBill;
    isDischarged = other.isDischarged;
    dischargedDate = other.dischargedDate;
    other.treatmentCount = 0;
    other.listCapacity = 0;
    other.treatmentList = nullptr;
    other.diagnosis = "";
    other.admissionDate = Date(0,0,0);
    other.assignedWard = "";
    other.isCritical = false;
    other.scheduledOpration = false;
    other.daysAdmitted = 0;
    other.wardRate = 0.0;
    other.finalBill = 0.0;
    other.setBill = false;
    other.isDischarged = false;
    other.dischargedDate = Date(0,0,0);
}

Patient& Patient::operator =(const Patient& other){
    if (this == &other) return *this;
    delete[] treatmentList;
    name = other.name;
    dob = other.dob;
    u_ID = other.u_ID;
    phoneNumber = other.phoneNumber;
    diagnosis = other.diagnosis;
    admissionDate = other.admissionDate;
    assignedWard = other.assignedWard;
    isCritical = other.isCritical;
    scheduledOpration = other.scheduledOpration;
    treatmentCount = other.treatmentCount;
    daysAdmitted = other.daysAdmitted;
    wardRate = other.wardRate;
    listCapacity = other.listCapacity;
    finalBill = other.finalBill;
    setBill = other.setBill;
    isDischarged = other.isDischarged;
    dischargedDate = other.dischargedDate;
    treatmentList = new Treatment[other.listCapacity];
    for (int i=0; i<other.treatmentCount; i++){
        treatmentList[i] = other.treatmentList[i];
    }
    return *this;

}

void Patient::setFinalBill(double b){
    finalBill = b;
    setBill = true;
}

void Patient::addTreatment(Treatment t){
    if (treatmentCount >= listCapacity) {
        int newCap = listCapacity * 2;
        if (newCap == 0) newCap = 100;
        Treatment* temp = new Treatment[newCap];
        for (int i = 0; i < treatmentCount; i++){
            temp[i] = treatmentList[i];
        }
        delete[] treatmentList;
        treatmentList = temp;
        listCapacity = newCap;
    }
    treatmentList[treatmentCount] = t;
    treatmentCount++;
}

void Patient::discharge(Date dischargeDate){
    isDischarged = true;
    dischargedDate = dischargeDate;
}

void Patient::display() const{
    Person::displayBasicInfo();
    cout<<"Diagonosis: "<<diagnosis<<"\nAssigned Ward: "<<assignedWard<<"\nAdmission Date: "<<admissionDate<<endl;
}

bool Patient::getCritical() const{
    return isCritical;
}

int Patient::getDaysAdmitted() const{
    return daysAdmitted;
}

double Patient::getWardRate() const{
    return wardRate;
}

bool Patient::isOperation(){
    return scheduledOpration;
}

Treatment Patient::getTreatmentAt(int index){
    return treatmentList[index];
}

bool Patient::getDischarged(){ return isDischarged;}

int Patient::getTreatmentCount(){
    return treatmentCount;
}

Treatment* Patient::getTreatments(){
    return treatmentList;

}

bool Patient::hasBeenTreatedBy(string staffMember){
    for (int i=0; i < treatmentCount; i++){
        if (treatmentList[i].getStaffName() == staffMember) return true;
    }
    return false;
}

Billing Patient::generateBill(){
    if (setBill) return Billing(finalBill);
    return Billing(*this);
}

Billing Patient::generateExactBill(double exactAmount){
    Billing b(exactAmount);
    return b;
}

string Patient::getWard() const{
    return assignedWard;
}
Patient::~Patient(){
    delete[] treatmentList;
}