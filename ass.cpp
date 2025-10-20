#include "ass.h"

ASS::ASS(double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond, bool retraitAutorise) : Compte(solde, decouvertAutorise, tauxInterets, plafond, anneeOuverture, iban, true, decouvertAutorise)
{
  this->solde = solde;
  this->iban = iban;
  this->decouvertAutorise = decouvertAutorise;
  this->tauxInterets = tauxInterets;
  this->anneeOuverture = anneeOuverture;
  this->plafond = plafond;
  this->retraitAutorise = retraitAutorise;
}

ASS &ASS::operator=(const ASS &affecte)
{
  solde = affecte.solde;
  iban = affecte.iban;
  decouvertAutorise = affecte.decouvertAutorise;
  tauxInterets = affecte.tauxInterets;
  anneeOuverture = affecte.anneeOuverture;
  plafond = affecte.plafond;
  return *this;
}

double ASS::CalculInterets()
{
  double somme;
  if (solde < plafond)
  {
    somme = solde;
  }
  somme = plafond;
  return ((somme * tauxInterets) / 100);
}

void ASS::AfficherCompte() const
{
  cout << RED << "-- Assurance vie : " << RESET << endl;

  cout << RED << "  solde : " << RESET << solde << endl;

  cout << RED << "  année d'ouverture : " << RESET << anneeOuverture << endl;

  cout << RED << "  taux d'intérêts : " << RESET << tauxInterets << endl;
}

bool ASS::VerifierSolde()
{
  if (solde < decouvertAutorise)
  {
    return false;
  }
  return true;
}

void ASS::TransfererFonds(double montant)
{
  solde -= montant;
  if (!(VerifierSolde()))
  {
    cout << "-- Transaction annulée !" << endl;
    cout << "-- Fonds insuffisants sur votre Livret A " << endl;
    solde += montant;
  }
}
double ASS::GetSolde() const
{
  return solde;
}

void ASS::SetSolde(double nvsolde)
{
  solde = nvsolde;
}

double ASS::GetTauxInt()
{
  return tauxInterets;
}

void ASS::SetTauxInt(double nvtaux)
{
  tauxInterets = nvtaux;
}

double ASS::GetDecouvert()
{
  return decouvertAutorise;
}

int ASS::GetAnneeOuv()
{
  return anneeOuverture;
}
void ASS::SetAnneeOuv(int nvannee)
{
  anneeOuverture = nvannee;
}
double ASS::GetPlafond()
{
  return plafond;
}

void ASS::SetPlafond(double nvplafond)
{
  plafond = nvplafond;
}

void ASS::SetDecouvert()
{
  decouvert = 0;
  decouvertAutorise = false;
}
void ASS::AutoriserRetrait()
{
  retraitAutorise = true;
}

bool ASS::GetRetraitAutorise()
{
  return retraitAutorise;
}

ASS::~ASS()
{
}

//Conversion
string ASS::ToString()
{
  //double solde, string iban, double decouvertAutorise, double tauxInterets, int anneeOuverture, double plafond
  return to_string(this->solde) + ";" + this->iban + ";" + to_string(this->decouvertAutorise) + ";" + to_string(this->tauxInterets) + ";" + to_string(this->anneeOuverture) + ";" + to_string(this->plafond);
  }
