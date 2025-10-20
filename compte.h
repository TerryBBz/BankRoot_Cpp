// Tristan 🔥

#include "date.h"

#ifndef COMPTE_H
#define COMPTE_H

class Compte
{
private:
protected:
    double solde;        // Solde disponible sur le comtpe
    double decouvert;    // Montant du découvert autorisé
    double tauxInterets; // Montant du taux sur le compte
    double plafond;      // Plafond limite pour le calcul des interets des interets
    int anneeOuverture;  // Va permettre le calcul des benefice des interets

    string iban; // ID identification d'un compte

    bool actif;             // Es ce que le compte est ouvert ?
    bool decouvertAutorise; // True si le découvert est autorisé sur ce compte

public:
    Compte(double solde = 0, double decouvert = 0, double tauxInteret = 0.03, double plafond = 20000, int anneOuverture = 2025, string iban = "NOIBAN", bool actif = 0, bool decouvertAutorise = 0);
    Compte(const Compte &other); // Constructeur par copie
    ~Compte();                   // Destructeur

    // Compte & operator = (const Compte & other); // Surcharge affectation

    friend ostream &operator<<(ostream &os, const Compte &obj); // Surcharge de << (pour cout l'objet)

    // virtual void CalculerInterets() = 0; // Calcule les interets en fonction du montant sur le compte du taux et du plafond
    //  virtual void TransfererFonds()=0; // Deplace de l'argent d'un compte a un autre
    bool VerifierSolde(double decouvertAutorise); // Permet de regarder si une transaction est faisable avant de l'effectuer -> découvert autorisé, solde suffisant ...

    //Gestion de donnée
    void SaveBanque();
    void LoadBanque();
};

#endif
