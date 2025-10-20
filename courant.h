#include <iostream>
#include <string>
using namespace std;

#include "compte.h"

#ifndef COURANT_H
#define COURANT_H

class Courant : public Compte
{
private:
public:
    Courant(double solde = 0, string iban = "FR76", double decouvertAutorise = 0, double tauxInterets = 2.0, int anneeOuverture = 2025, double plafond = 22950);

    ~Courant();

    Courant &operator=(const Courant &affecte);
    double CalculInterets();

    void AfficherCompte() const;

    void TransfererFonds(double montant);
    bool VerifierSolde();
    double GetSolde() const;
    void SetSolde(double nvsolde);
    double GetTauxInt() const;
    void SetTauxInt(double nvtaux);
    double GetDecouvert() const;
    void SetDecouvert(double montant);
    bool GetDecouvertAuto() const;
    void SetDecouvertAuto();
    int GetAnneeOuv() const;
    void SetAnneeOuv(int nvannee);
    double GetPlafond() const;
    void SetPlafond(double nvplafond);
    bool Debiter(double montant);
    bool Crediter(double montant);

    // Conversion
    string ToString();
};

#endif
