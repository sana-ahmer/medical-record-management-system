#include<iostream>
#include"../header/HospitalStaff.hpp"
#include"../header/Person.hpp"

HospitalStaff::HospitalStaff(string n, Date d, int i, string p, double s, string dep) : Person(n, d, i, p) , salary(s), department(dep) {}

void HospitalStaff::display() const{
    Person::displayBasicInfo();
    cout<<"Department: "<<department<<"\nSalary: "<<salary<<endl;
}

HospitalStaff::~HospitalStaff(){}