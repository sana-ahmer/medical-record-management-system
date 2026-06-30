#include<iostream>
#include<iomanip>
#pragma once
using namespace std;

struct Date{
    int day;
    int month;
    int year;
    Date(int d, int m, int y){
        day = d;
        month = m;
        year = y;
    }
    Date(){}
    friend ostream& operator<<(ostream& os, const Date& d){
        os << d.day << "/" << d.month << "/" << d.year << endl;
        return os;
    }
    bool operator ==(const Date& other) const{
        return ((other.day == day) && (other.month == month) && (other.year == year));
    }
};

class Person{
    protected:
        string name;
        Date dob;
        int u_ID;
        string phoneNumber;
    public:
        Person();
        Person(string n, Date d, int id, string p);
        void displayBasicInfo() const;
        virtual void display() const = 0;
        int getID();
        string getName();
        virtual ~Person();
};