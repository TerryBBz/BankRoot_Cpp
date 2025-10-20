#include <iostream>
#include <string>
using namespace std;

#include "Compte.h"

int main() {
    Compte test(1800,500,0.03,20000,2025,"FR7630003003897855",true,true);
    Compte test2;
    cout << test;
    //cout << test2;

    test.VerifierSolde(2300);
    test.VerifierSolde(2301);
}