#include <iostream>
#include <string>
using namespace std;

#include "livretA.h"

LivretA::LivretA(double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond) : Compte(solde, decouvertAutorise, tauxInterets, plafond, anneeOuverture, iban, true, decouvertAutorise)
{
    this->solde = solde;
    this->iban = iban;
    this->decouvertAutorise = decouvertAutorise;
    this->tauxInterets = tauxInterets;
    this->anneeOuverture = anneeOuverture;
    this->plafond = plafond;
}

LivretA &LivretA::operator=(const LivretA &affecte)
{
    solde = affecte.solde;
    iban = affecte.iban;
    decouvertAutorise = affecte.decouvertAutorise;
    tauxInterets = affecte.tauxInterets;
    anneeOuverture = affecte.anneeOuverture;
    plafond = affecte.plafond;
    return *this;
}

double LivretA::CalculInterets()
{
    double somme;
    if (solde < plafond)
    {
        somme = solde;
    }
    somme = plafond;
    return (somme * tauxInterets) / 100;
}

void LivretA::AfficherCompte() const
{
    cout << RED << "-- Livret A : " << RESET << endl;

    cout << RED << "  solde : " << RESET << solde << endl;

    cout << RED << "  année d'ouverture : " << RESET << anneeOuverture << endl;

    cout << RED << "  taux d'intérêts : " << RESET << tauxInterets << endl;

    cout << "" << endl;
}

bool LivretA::VerifierSolde()
{
    if (solde < decouvertAutorise)
    {
        return false;
    }
    return true;
}

void LivretA::TransfererFonds(double montant)
{
    solde -= montant;
    if (!(VerifierSolde()))
    {
        cout << "-- Transaction annulée !" << endl;
        cout << "-- Fonds insuffisants sur votre Livret A " << endl;
        solde += montant;
    }
}
double LivretA::GetSolde() const
{
    return solde;
}

void LivretA::SetSolde(double nvsolde)
{
    solde = nvsolde;
}

double LivretA::GetTauxInt()
{
    return tauxInterets;
}

void LivretA::SetTauxInt(double nvtaux)
{
    tauxInterets = nvtaux;
}

double LivretA::GetDecouvert()
{
    return decouvertAutorise;
}

int LivretA::GetAnneeOuv()
{
    return anneeOuverture;
}
void LivretA::SetAnneeOuv(int nvannee)
{
    anneeOuverture = nvannee;
}
double LivretA::GetPlafond()
{
    return plafond;
}

void LivretA::SetPlafond(double nvplafond)
{
    plafond = nvplafond;
}

LivretA::~LivretA()
{
}

//Conversion
string LivretA::ToString()
{
    //double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond)
  return to_string(this->solde) + ";" + this->iban + ";" + to_string(this->decouvertAutorise) + ";" + to_string(this->tauxInterets) + ";" + to_string(this->anneeOuverture) + ";" + to_string(this->plafond);
}
