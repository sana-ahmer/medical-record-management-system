#include<iostream>
#include<vector>
#include<algorithm>
#include<functional>
#include"../header/Hospital.hpp"
#include"../header/AppointmentBook.hpp"
#include"../header/Ward.hpp"
#include"../header/GeneralWard.hpp"
#include"../header/ICU.hpp"
#include"../header/SurgicalWard.hpp"
#include"../header/Patient.hpp"
#include"../header/HospitalStaff.hpp"
#include"../header/GeneralPractitioner.hpp"
#include"../header/Nurse.hpp"
#include"../header/Surgeon.hpp"
#include"../header/Billing.hpp"
#include"../header/Treatment.hpp"
#include"../header/Person.hpp"

void check(bool condition, const string& testName) {
    if (condition) cout << testName << ": PASS" << endl;
    else cout << testName << ": FAIL" << endl;
}

void TC01(){
    cout << "\n         -----TC-01: Polymorphic Display-----    \n";
    GeneralPractitioner gp("Dr.Ali", Date(12, 2, 1973), 12753, "0300-1231111", 250000, "General Medicine", 3000);
    Surgeon s("Dr.Wania", Date(20, 4, 1972), 22133, "0300-1922232", 400000, "Surgery", "Cardiothoracic", 12700);
    Nurse n("Miss Anna", Date(17,9,2003), 6478, "0330-2424546", 22764, "Nursing", "Ward AB", 223.4);
    Patient p("Hamza Arif", Date(23,3,2000), 1254, "0331-2443564", "Cancer",Date(3,3,2026), "Ward X");  
    vector<Person*> people = {&gp, &s, &n, &p};
    for (auto p : people){
        p->display();
        cout<<"\n";
    }
    check(true, "TC-01. Polymorphic Display");
}

void TC02(){
    cout << "\n       -----TC-02: Billing Operator Overloading-----    \n";
    Patient p1("Ali Arif", Date(23,10,2002), 1798, "0331-1873564", "Asthma",Date(3,8,2025), "Ward OX");
    p1.addTreatment(Treatment("Blood Test", 23455, "Dr.Ali"));
    p1.addTreatment(Treatment("Inhalers", 2465, "Miss Anna"));
    Patient p2("Saman Kazi", Date(5,5,1999), 1723, "0331-1871268", "Heart Attack",Date(4,2,2026), "Ward CD");
    p2.addTreatment(Treatment("Stenting", 13865, "Dr.Ali"));
    Billing b1 = p1.generateBill();
    Billing b2 = p2.generateBill();
    Billing combined = b1 + b2;
    check(combined.getTotalBill() == b1.getTotalBill() + b2.getTotalBill(), "Billing +:");
    check(!(b1 == b2), "Billing ==:");
    Billing b3 = b1;
    check((b1 == b3), "Billing copy:");
    cout<<combined;
}

void TC03(){
    cout << "\n        -----TC-03: Ward Comparison Operators-----    \n";
    GeneralWard w1("Ward OX", 20, 523);
    GeneralWard w2("ICU", 8, 323);
    Patient* patientList[12];
    for (int i=0; i<12; i++){
        if (i <5) patientList[i] = new Patient("name" + to_string(i), Date(3,6,1989), 54322, "0300-134653", "illness1", Date(12,4,2026), "Ward CD");
        else patientList[i] = new Patient("name" + to_string(i), Date(3,6,1989), 54322, "0300-134653", "illness1", Date(12,4,2026), "Ward AB");
    }
    for (int i = 0; i < 5; ++i)  w1.addPatient(patientList[i]);
    for (int i = 5; i < 12; ++i) w2.addPatient(patientList[i]);
    bool lessthancheck = (w1 < w2);
    bool greaterthancheck = (w2 > w1);
    bool notequalcheck = !(w1 == w2);
 
    check(lessthancheck && greaterthancheck && notequalcheck, "TC-03");
    for (int i = 0; i < 12; ++i) delete patientList[i];
}

void TC04(){
    cout << "\n        -----TC-04: ICU Admission Rule Enforcement------    \n";
    Patient critical("Sara", Date(1,1,1983), 2353, "0322-646452", "Cardiac Arrest", Date(10,4,2026), "ICU", 0.0, true, true);
    Patient routine("Amna", Date(1,2,1995), 2353, "0322-246552", "Ankle fracture", Date(10,4,2026), "ICU", 0.0, false, false);
    ICU icu("ICU", 100, 345);
    GeneralWard gw("Geneal", 40, 213);
    check(icu.addPatient(&critical) == true, "Critical Patient Accepted"); // critical patient accepted
    check(icu.addPatient(&routine) == false, "Non-Critical Patient Rejected"); // non-critical rejected
    check(gw.addPatient(&routine) == true, "General Ward accepts all");
}

void TC05(){
    cout << "\n        ------TC-05: Double-Booking Prevention------    \n";
    GeneralPractitioner gp("Dr.Ali", Date(12, 2, 1973), 12753, "0300-1231111", 250000, "General Medicine", 3000);
    Patient p1("Hamza Arif", Date(23,3,2000), 1254, "0331-2443564", "Cancer",Date(3,3,2026), "Ward X");  
    Patient p2("Saman Kazi", Date(5,5,1999), 1723, "0331-1871268", "Heart Attack",Date(4,2,2026), "Ward CD");
    AppointmentBook book;
    string time = "10:00";
    Date dt(10,4,2026);
    Appointment a1(p1, gp, dt, time);
    bool assign1 = book.addAppointment(a1);
    Appointment a2(p2, gp, dt, time);
    bool assign2 = book.addAppointment(a2);
    time = "11:00";
    Appointment a3(p2, gp, dt, time);
    bool assign3 = book.addAppointment(a3);
    check(assign1 && !assign2 && assign3, "Double Booking rejected");
}

void TC06(){
    cout << "\n         -----TC-06: Copy Independence-----    \n";
    Patient original("Ahmed", Date(7,9,2006), 69766, "0300-24359809", "Back Pain",Date(31,1,2026), "Ward AB"); 
    original.addTreatment(Treatment("X-Ray", 7200, "Dr. Asif"));
    Patient copy = original; 
    copy.addTreatment(Treatment("MRI", 8000, "Dr. Asif"));
    bool pass = (original.getTreatmentCount() == 1 && copy.getTreatmentCount() == 2);
    check(pass, "Original still has one treatment not two");
}


void TC07(){
    cout << "\n           -----TC-07: Move Semantics-----    \n";
    Hospital h;
    Patient p("Ahmed", Date(7,9,2006), 69766, "0300-24359809", "Back Pain",Date(31,1,2026), "Ward AB"); 
    int id = p.getID();
    h.admit(p);
    h.discharge(id);
    check(!h.isAdmitted(p.getID()), "Not Admitted anymore: ");
    check(h.isArchived(p.getID()), "Archived: ");
}
    
void TC08(){
    cout << "\n          -----TC-08: Composable Lambdas-----    \n";
    Hospital h;
    for (int i = 0; i < 7; ++i) {
        Patient pt("Patient" + to_string(i), Date(1,1,2007), 2543, "0330-54458987", "Cold Fever", Date(1,4,2026), "General", 223.5, false, false);
        h.admit(pt);
    }
    for (int i = 0; i < 3; ++i) {
        Patient pt("CriticalPt" + to_string(i), Date(1,1,2003), 42432, "0330-980948", "Heart Failure", Date(1,4,2026), "ICU", 332.34, true, false);
        h.admit(pt);
    }
    auto criticalInICU = h.filterPatients([](const Patient& p) { return p.getCritical() && p.getWard() == "ICU"; });
    int expectedCount = 3;
    check((int)criticalInICU.size() == expectedCount, "Correct filter results:");
    auto byBill = h.sortPatients([](Patient& a, Patient& b) {return a.generateBill().getTotalBill() < b.generateBill().getTotalBill();});
    check((byBill.size() == 10), "Correct sort results");
}

void TC09(){
    cout << "\n         -----TC-09: Staff Billing Rate Polymorphism------    \n";
    GeneralPractitioner gp1("Dr.Ali", Date(12, 2, 1973), 12753, "0300-1231111", 250000, "General Medicine", 3000);
    Nurse n1("Miss Anna", Date(17,9,2003), 6478, "0330-2424546", 22764, "Nursing", "Ward AB", 223.4);
    Surgeon s1("Dr.Wania", Date(20, 4, 1972), 22133, "0300-1922232", 400000, "Surgery", "Cardiothoracic", 12700);
    vector<HospitalStaff*> staff = {&gp1, &s1, &n1};
    double gpRate = 0.0, surgeonRate = 0.0, nurseRate = 0.0;
    int i = 0;
    for (auto* s : staff) {
        double rate = s->calculateBillingRate();
        std::cout << s->getName() << ": PKR " << rate << "\n";
        if (i == 0) gpRate      = rate;
        if (i == 1) surgeonRate = rate;
        if (i == 2) nurseRate   = rate;
        i++;
    }
    check((surgeonRate > gpRate) && (gpRate != nurseRate) && (surgeonRate != nurseRate), "All bills different");
}

void TC10() {
    std::cout << "\n         -----TC-10: Revenue Report-----    \n";
    Patient p1("Hamza Arif", Date(23,3,2000), 1254, "0331-2443564", "Cancer",Date(4,2,2026), "Ward A");  
    Patient p2("Saman Kazi", Date(5,5,1999), 1723, "0331-1871268", "Heart Attack",Date(4,2,2026), "Ward A");
    Patient p3("Ahmed", Date(7,9,2006), 69766, "0300-24359809", "Back Pain",Date(4,2,2026), "Ward A"); 

    Hospital h;
    h.admit(p1);
    h.admit(p2);
    h.admit(p3);
    h.dischargeWithExactBill(p1.getID(), 10000);
    h.dischargeWithExactBill(p2.getID(), 15000);
    h.dischargeWithExactBill(p3.getID(), 8000);
    double revenue = h.wardRevenue("Ward A");
    check(revenue == 33000, "Correct Total:");
}   

int main(){
    cout << "                MediCore Test Suite\n";
    TC01();
    TC02();
    TC03();
    TC04();
    TC05();
    TC06();
    TC07();
    TC08();
    TC09();
    TC10();
}
//to run open command line and enter following:
// g++ -I ./header ./source/*.cpp ./main/main.cpp -o medicore
// .\medicore