#include<iostream>
#include"../header/Ward.hpp"
#include"../header/Patient.hpp"

Ward::Ward(string n, int c, double r) : name(n) , capacity(c), w_rate(r), patientCount(0){
    admitted_patients = new Patient[capacity];
}

bool Ward::addPatient(Patient* p){
    if (patientCount >= capacity) return false;
    if (!isAcceptable(p)) return false;
    admitted_patients[patientCount] = *p;
    patientCount++;
    return true;
}

void Ward::removePatient(int p_id){
    for (int i=0; i<patientCount; i++){
        if (admitted_patients[i].getID() == p_id){
            for (int j=i; j<patientCount-1; j++){
                admitted_patients[j] = admitted_patients[j+1];
            }
            patientCount--;
            return;
        }
    }
}

int Ward::getCapacity(){
    return capacity;
}

double Ward::getWardRate(){
    return w_rate;
}

int Ward::getPatientCount(){
    return patientCount;
}

double Ward::getOccupancy() const{
    if (capacity > 0.0){
        return (double)patientCount / capacity;
    } else return 0.0;
}

bool Ward::operator <(const Ward& other) const {
    return getOccupancy() < other.getOccupancy();
}

bool Ward::operator >(const Ward& other) const{
    return getOccupancy() > other.getOccupancy();
}

bool Ward::operator ==(const Ward& other) const{
    return getOccupancy() == other.getOccupancy();
}

void Ward::display() const{
    cout<<"Ward: "<<name<<"\nCapacity: "<<capacity<<"\nPatients: "<<patientCount<<"\nOccupancy: "<<getOccupancy() * 100 <<"%\n";
}

Ward::~Ward(){
    delete[] admitted_patients;
}