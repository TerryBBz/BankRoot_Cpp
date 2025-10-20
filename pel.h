#include <iostream>
#include <string>
using namespace std;

#include "compte.h"

#ifndef PEL_H
#define PEL_H

class PEL : public Compte
{
private:
public:
    bool depotPossible;
    PEL(double solde = 0, string iban = "FR76", double decouvertAutorise = 0, double tauxInterets = 2.0, int anneeOuverture = 2025, double plafond = 92000, bool depotPossible = true);

    ~PEL();

    PEL &operator=(const PEL &affecte);
    double CalculInterets();
    void AfficherCompte() const;
    void TransfererFonds(double montant);
    bool VerifierSolde();
    double GetSolde() const;
    void SetSolde(double nvsolde);
    double GetTauxInt();
    void SetTauxInt(double nvtaux);
    double GetDecouvert();
    void SetDecouvert();
    int GetAnneeOuv();
    void SetAnneeOuv(int nvannee);
    double GetPlafond();
    void SetPlafond(double nvplafond);

    // Conversion
    string ToString();
};

#endif
