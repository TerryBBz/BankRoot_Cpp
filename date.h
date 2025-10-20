#ifndef DATE_H
#define DATE_H

using namespace std;

#include <iostream>
#include <string>

//----- COULEURS TERMINAL -----
const string GREY = "\033[90m";
const string RED = "\033[31m";
const string REDBLINK = "\033[5;31m";
const string GREEN = "\033[32m";
const string RESET = "\033[0m";
//-----------------------------

// //----- COULEURS TERMINAL -----
// #define GREY "\033[90m";
// #define RED "\033[31m";
// #define REDBLINK "\033[5;31m";
// #define GREEN "\033[32m";
// #define RESET "\033[0m";
// //-----------------------------

class Date
{
private:
    int jour;
    int mois;
    int an;

protected:
public:
    // Constructeurs
    Date(int jour = 1, int mois = 1, int an = 2025);
    Date(const Date &copie);
    ~Date();

    // opérateurs
    Date &operator=(const Date &date);
    bool operator==(const Date &D1) const;

    // friends
    friend ostream &operator<<(ostream &out, const Date &date);
    friend istream &operator>>(istream &in, Date &date);

    // Getters et Setters
    void SetDate();
    string GetDate() const;

    // Fonctions
    bool IsValide() const;
    bool IsBissextile(int an) const;

    // Conversion
    string ToString();
};

#endif
