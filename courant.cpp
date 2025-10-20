#include <iostream>
#include <string>
using namespace std;

#include "courant.h"

Courant::Courant(double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond) : Compte(solde, decouvertAutorise, tauxInterets, plafond, anneeOuverture, iban, true, decouvertAutorise)
{
    this->solde = solde;
    this->iban = iban;
    this->decouvertAutorise = decouvertAutorise;
    this->tauxInterets = tauxInterets;
    this->anneeOuverture = anneeOuverture;
    this->plafond = plafond;
}

Courant &Courant::operator=(const Courant &affecte)
{
    solde = affecte.solde;
    iban = affecte.iban;
    decouvertAutorise = affecte.decouvertAutorise;
    tauxInterets = affecte.tauxInterets;
    anneeOuverture = affecte.anneeOuverture;
    plafond = affecte.plafond;
    return *this;
}

double Courant::CalculInterets()
{
    double somme;
    if (solde < plafond)
    {
        somme = solde;
    }
    somme = plafond;
    return (somme * tauxInterets) / 100;
}

void Courant::AfficherCompte() const
{
     cout << RED << "-- Compte courant : " << RESET << endl;

    cout << RED << "  solde : " << RESET << solde << endl;

    cout << RED << "  année d'ouverture : " << RESET << anneeOuverture << endl;

    cout << RED << "  taux d'intérêts : " << RESET << tauxInterets << endl;

    cout << RED << "  découvert autorisé : " << RESET << decouvert << endl;

    cout << "" << endl;
}

bool Courant::VerifierSolde()
{
    if (solde < decouvert)
    {
        return false;
    }
    return true;
}

void Courant::TransfererFonds(double montant)
{
    solde -= montant;
    if (!(VerifierSolde()))
    {
        cout << "-- Transaction annulée !" << endl;
        cout << "-- Fonds insuffisants sur votre Livret A " << endl;
        solde += montant;
    }
}

bool Courant::GetDecouvertAuto() const
{
    return decouvertAutorise;
}

void Courant::SetDecouvertAuto()
{
    string choix;
    cout << "Voulez-vous autoriser le découvert sur votre compte courant ? o/n " << endl;
    cin >> choix;
    if (choix == "o" || choix == "O")
        decouvertAutorise = true;
    else
    {
        decouvertAutorise = false;
        decouvert = 0;
    }
}

double Courant::GetSolde() const
{
    return solde;
}

void Courant::SetSolde(double nvsolde)
{
    solde = nvsolde;
}

double Courant::GetTauxInt() const
{
    return tauxInterets;
}

void Courant::SetTauxInt(double nvtaux)
{
    tauxInterets = nvtaux;
}

double Courant::GetDecouvert() const
{
    return decouvert;
}

int Courant::GetAnneeOuv() const
{
    return anneeOuverture;
}
void Courant::SetAnneeOuv(int nvannee)
{
    anneeOuverture = nvannee;
}
double Courant::GetPlafond() const
{
    return plafond;
}

void Courant::SetPlafond(double nvplafond)
{
    plafond = nvplafond;
}

Courant::~Courant()
{
}

void Courant::SetDecouvert(double montant)
{
    decouvert = montant;
}

bool Courant::Debiter(double montant)
{
    double soldeApresTransaction = 0;
    soldeApresTransaction = solde - montant;
    if (soldeApresTransaction >= 0)
    { // Si le solde est superieur apres la transaction a zero return 1
        cout << GREEN << "Succès : L'opération s'est déroulée sans erreur." << RESET << endl;
        solde = soldeApresTransaction;
        return 1;
    }
    else
    { // Cas ou le solde apres transaction est négatif
        if (decouvertAutorise == false || decouvert == 0)
        {
            cout << REDBLINK << "Erreur, découvert non autorisé." << RESET << endl;
            return 0;
        }
        if (decouvertAutorise == true)
        { // Si on a le droit au decouvert
            if (soldeApresTransaction < (decouvert * -1))
            {
                cout << REDBLINK << "Attention : La transaction dépasse votre découvert autorisé -> AGIO" << RESET << endl;
                solde = soldeApresTransaction - 8;
                return 1;
            } // Renvoi   si le solde apres transaction est supérieur au découvert autorisé
            else
            {
                cout << GREEN << "Succès : La transaction s'est déroulée sans erreur." << RESET << endl;
                solde = soldeApresTransaction;
                return 1;
            }
        }
    }
    return 0;
}

bool Courant::Crediter(double montant)
{
    double total = GetSolde() + montant;
    SetSolde(total);
    return true;
}

//Conversion
string Courant::ToString()
{
    //double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond)
  return to_string(this->solde) + ";" + this->iban + ";" + to_string(this->decouvertAutorise) + ";" + to_string(this->tauxInterets) + ";" + to_string(this->anneeOuverture) + ";" + to_string(this->plafond);
}
