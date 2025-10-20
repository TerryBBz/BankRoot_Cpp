#include <iostream>
#include <string>
using namespace std;

#include "pel.h"

PEL::PEL(double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond, bool depotPossible) : Compte(solde, decouvertAutorise, tauxInterets, plafond, anneeOuverture, iban, true, decouvertAutorise)
{
    this->solde = solde;
    this->iban = iban;
    this->decouvertAutorise = decouvertAutorise;
    this->tauxInterets = tauxInterets;
    this->anneeOuverture = anneeOuverture;
    this->plafond = plafond;
    this->depotPossible = depotPossible;
}

PEL &PEL::operator=(const PEL &affecte)
{
    solde = affecte.solde;
    iban = affecte.iban;
    decouvertAutorise = affecte.decouvertAutorise;
    tauxInterets = affecte.tauxInterets;
    anneeOuverture = affecte.anneeOuverture;
    plafond = affecte.plafond;
    return *this;
}

double PEL::CalculInterets()
{
    double somme;
    if (solde < plafond)
    {
        somme = solde;
    }
    somme = plafond;
    return (somme * tauxInterets) / 100;
}

void PEL::AfficherCompte() const
{
    cout << RED << "-- PEL : " << RESET << endl;

    cout << RED << "  solde : " << RESET << solde << endl;

    cout << RED << "  année d'ouverture : " << RESET << anneeOuverture << endl;

    cout << RED << "  taux d'intérêts : " << RESET << tauxInterets << endl;

    cout << "" << endl;
}

bool PEL::VerifierSolde()
{
    if (solde < decouvertAutorise)
    {
        return false;
    }
    return true;
}

void PEL::TransfererFonds(double montant)
{
    solde -= montant;
    if (!(VerifierSolde()))
    {
        cout << "-- Transaction annulée !" << endl;
        cout << "-- Fonds insuffisants sur votre Livret A " << endl;
        solde += montant;
    }
}
double PEL::GetSolde() const
{
    return solde;
}

void PEL::SetSolde(double nvsolde)
{
    solde = nvsolde;
}

double PEL::GetTauxInt()
{
    return tauxInterets;
}

void PEL::SetTauxInt(double nvtaux)
{
    tauxInterets = nvtaux;
}

double PEL::GetDecouvert()
{
    return decouvertAutorise;
}

int PEL::GetAnneeOuv()
{
    return anneeOuverture;
}
void PEL::SetAnneeOuv(int nvannee)
{
    anneeOuverture = nvannee;
}
double PEL::GetPlafond()
{
    return plafond;
}

void PEL::SetPlafond(double nvplafond)
{
    plafond = nvplafond;
}

PEL::~PEL()
{
}

//Conversion
string PEL::ToString()
{
    //double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond, bool depotPossible
  return to_string(this->solde) + ";" + this->iban + ";" + to_string(this->decouvertAutorise) + ";" + to_string(this->tauxInterets) + ";" + to_string(this->anneeOuverture) + ";" + to_string(this->plafond)+ ";" + to_string(this->depotPossible);
}
