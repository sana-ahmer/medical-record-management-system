#include<iostream>
#pragma once
#include"../header/Ward.hpp"

class ICU : public Ward {
    public:
        ICU(string n, int c, double r);
        bool isAcceptable(Patient* p) override;
};