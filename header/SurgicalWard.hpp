#include<iostream>
#pragma once
#include"../header/Ward.hpp"

class SurgicalWard : public Ward {
    public:
        SurgicalWard(string n, int c, double r);
        bool isAcceptable(Patient* p) override;
};