#include<iostream>
#include"../header/Person.hpp"

Person::Person() : u_ID(0){}

Person::Person(string n, Date d, int id, string p) : name(n) , dob(d), u_ID(id), phoneNumber(p) {}

void Person::displayBasicInfo() const{
    cout<<"Name: "<<name<<"\nDate Of Birth: "<<dob<<"ID number: "<<u_ID<<"\nPhone Number: "<<phoneNumber<<endl;
}

int Person::getID(){
    return u_ID;
}

string Person::getName(){
    return name;
}
Person::~Person(){}