#include<iostream>
#pragma once
#include"../header/Ward.hpp"

class GeneralWard : public Ward {
    public:
        GeneralWard(string n, int c, double r);
        bool isAcceptable(Patient* p) override;
};