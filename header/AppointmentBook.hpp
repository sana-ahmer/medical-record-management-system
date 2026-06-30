#pragma once
#include<iostream>
#include"../header/Patient.hpp"
#include"../header/Person.hpp"
#include"../header/HospitalStaff.hpp"
using namespace std;

struct Appointment{
    Patient* patient;
    HospitalStaff* staffMember;
    Date date;
    string timeSlot;

    Appointment() : patient(nullptr), staffMember(nullptr), timeSlot("") {}

    Appointment(Patient& p, HospitalStaff& s, const Date& d, const string& t) : patient(&p), staffMember(&s), date(d), timeSlot(t) {}
};

class AppointmentBook {
    private:
        Appointment* appointmentList;
        int appointCount;
        int capacity;
    public:
        AppointmentBook();
        bool addAppointment(Appointment& add_app);
        bool cancelAppointment(Patient* p, HospitalStaff* staffMem, Date date, string time);
        int getAppointByStaff(HospitalStaff* staffMem, Date date);
        int getAppointByPatient(Patient* p);
        int getCount();
        bool doubleBookedCheck(HospitalStaff* staffMem, Date date, string time);
        ~AppointmentBook();
    };  
