#ifndef CLIENT_H
#define CLIENT_H

#include "date.h"
#include <ios>
#include <filesystem>
#include <iostream>
#include <string>
#include <iomanip>
#include "courant.h"
#include "ass.h"
#include "pel.h"
#include "livretA.h"

using namespace std;

class Client
{
private:
  string nom;
  string prenom;
  Date dob;
  int ID;
  string dossier;

  bool aCourant = false;
  bool aLivretA = false;
  bool aPEL = false;
  bool aAssuranceVie = false;

public:
  Courant cCourant;
  ASS cAss;
  PEL cPel;
  LivretA cLivretA;
  // Constructeur
  Client(string nom = "null", string prenom = "null", Date dob = Date(), int ID = -1,
         ASS cAss = ASS(), Courant cCourant = Courant(), PEL cPel = PEL(), LivretA cLivretA = LivretA(),
         bool aCourant = false, bool aLivretA = false, bool aPEL = false, bool aAssuranceVie = false);

  // Constructeur par copie
  Client(const Client &copie);

  // Destructeur
  ~Client();

  // Surcharge opérateur =
  Client &operator=(const Client &copie);

  // Getters
  string GetNom() const;
  string GetPrenom() const;
  Date GetDOB() const;
  int GetID() const;
  string GetDossier() const;

  int GetSolde() const; // #########

  // Setters
  void SetNom();
  void SetPrenom();
  void SetDOB();
  void SetID(int newID);

  // Méthodes
  void CreateDirectory();
  // void SaveData();
  void DebiterCourant(double montant);
  void CrediterCourant(double montant);
  void CreerLog(const string &compteEmetteur, const string &compteDestinataire, const string &message);
  void ModifierClient();
  void LireGlobal() const;
  void LireGlobal10() const;
  void virement_interne(int montant);
  Client SaisirClient();

  void OuvrirCourant();
  void OuvrirLivretA();
  void OuvrirPEL();
  void OuvrirAss();

  void FermerCourant();
  void FermerLivretA();
  void FermerPEL();
  void FermerAss();

  // Surcharges
  friend istream &operator>>(istream &in, Client &client);
  friend ostream &operator<<(ostream &out, const Client &client);

  //Conversion
  string ToString();

  //Get ACompte
  bool GetaCourant();
  bool GetaLivretA();
  bool GetaPEL();
  bool GetaAssuranceVie();
};

#endif
