#include<iostream>
#include"../header/AppointmentBook.hpp"
#include"../header/Person.hpp"

AppointmentBook::AppointmentBook() : appointCount(0), capacity(100) {
    appointmentList = new Appointment[capacity];
}

bool AppointmentBook::addAppointment(Appointment& add_app){
    if (doubleBookedCheck(add_app.staffMember, add_app.date, add_app.timeSlot)){
        return false;
    }
    if (appointCount >= capacity){
        capacity *= 2;
        if (capacity == 0) capacity = 1;
        Appointment* temp = new Appointment[capacity];
        for (int i = 0; i < appointCount; i++){
            temp[i] = appointmentList[i];
        }
        delete[] appointmentList;
        appointmentList = temp;
    }
    appointmentList[appointCount] = add_app;
    appointCount++;
    return true;
}

bool AppointmentBook::doubleBookedCheck(HospitalStaff* staffMem, Date date, string time){
    for (int i = 0; i < appointCount; i++){
        if (appointmentList[i].staffMember->getID() == staffMem->getID() && appointmentList[i].date == date && appointmentList[i].timeSlot == time){
            return true;
        }
    }
    return false;
}

int AppointmentBook::getAppointByStaff(HospitalStaff* staffMem, Date date){
    int count = 0;
    for (int i = 0; i < appointCount; i++){
        if (appointmentList[i].staffMember == staffMem && appointmentList[i].date == date){
            count++;
        }
    }
    return count;
}

int AppointmentBook::getAppointByPatient(Patient* p){
    int count = 0;
    for (int i = 0; i < appointCount; i++){
        if (appointmentList[i].patient == p){
            count++;
        }
    }
    return count;
}

int AppointmentBook::getCount(){ return appointCount;}

bool AppointmentBook::cancelAppointment(Patient* p, HospitalStaff* staffMem, Date date, string time){
    for (int i = 0; i < appointCount; i++){
        if (appointmentList[i].patient == p && appointmentList[i].staffMember->getID() == staffMem->getID() && appointmentList[i].date == date && appointmentList[i].timeSlot == time){
            for (int j = i; j < appointCount - 1; j++){
                appointmentList[j] = appointmentList[j + 1];
            }
            appointCount--;
            return true;
        }
    }
    return false;
}

AppointmentBook::~AppointmentBook(){
    delete[] appointmentList;
}