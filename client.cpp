#include "client.h"
#include "date.h"
#include <cstring>
#include <iostream>
#include <cstdlib>
#include <istream>
#include <fstream>
#include <vector>

// Constructeur
Client::Client(string nom, string prenom, Date dob, int ID,
               ASS cAss, Courant cCourant, PEL cPel, LivretA cLivretA,
               bool aCourant, bool aLivretA, bool aPEL, bool aAssuranceVie)
    : nom(nom), prenom(prenom), dob(dob), ID(ID),
      cAss(cAss), cCourant(cCourant), cPel(cPel), cLivretA(cLivretA),
      aCourant(aCourant), aLivretA(aLivretA), aPEL(aPEL), aAssuranceVie(aAssuranceVie)
{
}

// Constructeur par copie
Client::Client(const Client &copie)
    : nom(copie.nom), prenom(copie.prenom), dob(copie.dob), ID(copie.ID),
      cAss(copie.cAss), cCourant(copie.cCourant), cPel(copie.cPel), cLivretA(copie.cLivretA),
      aCourant(copie.aCourant), aLivretA(copie.aLivretA), aPEL(copie.aPEL), aAssuranceVie(copie.aAssuranceVie)
{
}

// Destructeur
Client::~Client() {}

void Client::CreateDirectory()
{
  dossier = nom + prenom + dob.GetDate();
  for (size_t i = 0; i < dossier.size(); ++i) // j'enlève les / qui peuvent pas être dans le nom du dossier
  {
    if (dossier[i] == '/')
      dossier[i] = '-'; // on peut mettre aussi "_"
  }
  string creerdossier = "mkdir " + dossier; // je cree le nom de la commande system
  try
  {
    system(creerdossier.c_str()); // je cree le dossier qui s'appelle TerryMichelJour-Mois-An
  }
  catch (...)
  {
  }

  string chemin = dossier + "/global.txt"; // creation du fichier global
  ofstream globalFile(chemin);
  globalFile.close();
}

// void Client::CreateDirectory()
// {
//   string directory_name(this->nom + "_" + this->prenom);

//   filesystem::create_directory(directory_name)
//       ? cout << "created directory - " << directory_name << endl
//       : cout << "create_directory() failed" << endl;
// }

// void Client::SaveData()
// {
//   ofstream file(this->nom + "_" + this->prenom + "/livretA.txt");

//   if (file)
//   {
//     file << "╔═══════════════════════════════╗" << endl;
//     file << left << "║" << setw(31) << this->GetNom() << "║" << endl;
//     file << left << "║" << setw(31) << this->GetPrenom() << "║" << endl;
//     file << "║-------------------------------║" << endl;
//     file << "║                               ║" << endl;
//     file << "║Historique:                    ║" << endl;
//     file << "╠═══════════════════════════════╣" << endl;
//     file << "║ D/C | Montant    | Solde      ║" << endl;
//     file << "╠═══════════════════════════════╣" << endl;

//     file << "║                               ║" << endl;
//     file << "║      Solde Total: " << setw(13) << right << this->cLivretA.GetSolde() << " ║" << endl;
//     file << "╚═══════════════════════════════╝" << endl;
//     file << "        By Mi-Shell Corporation ®" << endl;

//     file.close();
//   }
//}

void Client::virement_interne(int montant)
{
  int choix_depart;
  int choix_destination;
  bool saisievalide = false;
  double soldeactuel;
  double decouvert;
  int choixSaisie;

  // demande de la saisie du compte de départ
  // ! --- on ne peut pas retirer depuis l'assurance vie.
  cout << "-- Depuis quel compte voulez-vous virer de l'argent ?" << endl;
  cout << "   -Tapez 1 pour le compte courant" << endl;
  if (aLivretA)
  {
    cout << "   -Tapez 2 pour le Livret A" << endl;
  }
  if (aPEL)
  {
    cout << "   -Tapez 3 pour le PEL" << endl;
  }

  if (aAssuranceVie && cAss.GetRetraitAutorise())
  // on peut retirer de l'argent depuis l'assurance vie 7 ans après sa création.
  {
    cout << "   -Tapez 4 pour l'Assurance vie" << endl;
  }
  cin >> choix_depart;

  // on doit reset l'affichage.

  // première vérif de saisie.
  if ((choix_depart == 1 && aCourant) || (choix_depart == 2 && aLivretA) || (choix_depart == 3 && aPEL) || (choix_depart == 4 && aAssuranceVie && cAss.GetRetraitAutorise()))
  {
    saisievalide = true;
  }

  // si la saisie est mauvaise,
  while (!saisievalide)
  {
    cout << "-- Depuis quel compte voulez-vous virer de l'argent ?" << endl;
    cout << "   -Tapez 1 pour le compte courant" << endl;
    if (aLivretA)
    {
      cout << "   -Tapez 2 pour le Livret A" << endl;
    }
    if (aPEL)
    {
      cout << "   -Tapez 3 pour le PEL" << endl;
    }

    if (aAssuranceVie && cAss.GetRetraitAutorise())
    // on peut retirer de l'argent depuis l'assurance vie 7 ans après sa création.
    {
      cout << "   -Tapez 4 pour l'Assurance vie" << endl;
    }

    cin >> choix_depart;
   if ((choix_depart == 1 && aCourant) || (choix_depart == 2 && aLivretA) || (choix_depart == 3 && aPEL) || (choix_depart == 4 && aAssuranceVie && cAss.GetRetraitAutorise()))
  {
    saisievalide = true;
  }
  }

  //__________compte de départ choisi_________________

  saisievalide = false;

  // ____________CAS DU COMPTE COURANT ___________
  if (choix_depart == 1)
  {
    cout << "-- Vers quel compte voulez-vous virer de l'argent ?" << endl;
    if (aLivretA)
    {
      cout << "-Tapez 1 pour le Livret A" << endl;
    }
    if (aPEL && cPel.depotPossible)
    {
      cout << "-Tapez 2 pour le PEL" << endl;
    }
    if (aAssuranceVie)
    {
      cout << "-Tapez 3 pour l' Assurance vie" << endl;
    }
    cin >> choix_destination;

    if ((choix_destination == 1 && aLivretA) || (choix_destination == 2 && aPEL && cPel.depotPossible) || (choix_destination == 3 && aAssuranceVie))
    {
      saisievalide = true;
    }

    while (!saisievalide)
    {
      cout << "-- Saisie invalide ! --" << endl;
      cout << "Entrez une des options du menu : " << endl;
      if (aLivretA)
      {
        cout << "-Tapez 1 pour le Livret A" << endl;
      }
      if (aPEL && cPel.depotPossible)
      {
        cout << "-Tapez 2 pour le PEL" << endl;
      }
      if (aAssuranceVie)
      {
        cout << "-Tapez 3 pour l' Assurance vie" << endl;
      }
      cin >> choix_destination;
      if ((choix_destination == 1 && aLivretA) || (choix_destination == 2 && aPEL) || (choix_destination == 3 && aAssuranceVie))
      {
        saisievalide = true;
      }
    }

    // On s'occupe maintenant du transfert de fonds.

    soldeactuel = cCourant.GetSolde();
    decouvert = cCourant.GetDecouvert();

    if (soldeactuel - montant < (-1) * decouvert)
    {
      cout << "Attention, cette transaction fera payer des agios !" << endl;
      cout << "Voulez-vous continuer ?" << endl;
      cout << "Tapez 1 pour oui" << endl;
      cout << "Tapez 2 pour non" << endl;
      cin >> choixSaisie;

      while (!((choixSaisie == 1) || (choixSaisie == 2)))
      {
        cout << "Saisissez une valeur valide !" << endl;
        cout << "Tapez 1 pour oui" << endl;
        cout << "Tapez 2 pour non" << endl;
        cin >> choixSaisie;
      }

      if (choixSaisie == 2)
      {
        cout << "-- Transaction annulée !" << endl;
        return;
      }

      cCourant.SetSolde(soldeactuel - montant - 8);
    }
    else
    {
      cCourant.SetSolde(soldeactuel - montant);
    }

    // Log débit
    string msgDebit = "Virement interne : débit de " + to_string(montant) + " € du Compte Courant — Solde : " + to_string(cCourant.GetSolde()) + " €";

    // Cas du livret A en destination.
    if (choix_destination == 1)
    {
      soldeactuel = cLivretA.GetSolde();
      cLivretA.SetSolde(soldeactuel + montant);

      CreerLog("courant", "livretA", msgDebit);
      CreerLog("courant", "livretA", "Virement interne : crédit de " + to_string(montant) + " € vers Livret A — Solde : " + to_string(cLivretA.GetSolde()) + " €");
    }

    // Cas du PEL en destination
    if (choix_destination == 2 && cPel.depotPossible)
    {
      soldeactuel = cPel.GetSolde();
      cPel.SetSolde(soldeactuel + montant);

      CreerLog("courant", "pel", msgDebit);
      CreerLog("courant", "pel", "Virement interne : crédit de " + to_string(montant) + " € vers PEL — Solde : " + to_string(cPel.GetSolde()) + " €");
    }

    if (!cPel.depotPossible)
    {
      cout << "--- Vous ne pouvez plus déposer d'argent sur votre PEL !" << endl;
      cout << "--- Opération annulée !" << endl;
      return;
    }

    // Cas de l'assurance vie en destination
    if (choix_destination == 3)
    {
      soldeactuel = cAss.GetSolde();
      cAss.SetSolde(soldeactuel + montant);

      CreerLog("courant", "ass", msgDebit);
      CreerLog("courant", "ass", "Virement interne : crédit de " + to_string(montant) + " € vers Assurance Vie — Solde : " + to_string(cAss.GetSolde()) + " €");
    }
  }

  // _______CAS DU COMPTE DE DÉPART LIVRET A__________
  if (choix_depart == 2)
  {
    soldeactuel = cLivretA.GetSolde();
    if (soldeactuel - montant < 0)
    {
      cout << "---Transaction impossible !" << endl;
      cout << "---Fonds insuffisants !" << endl;
      return;
    }

    cLivretA.SetSolde(soldeactuel - montant);
    soldeactuel = cCourant.GetSolde();
    cCourant.SetSolde(soldeactuel + montant);

    CreerLog("livretA", "courant", "Virement interne : débit de " + to_string(montant) + " € du Livret A — Solde : " + to_string(cLivretA.GetSolde()) + " €");
    CreerLog("livretA", "courant", "Virement interne : crédit de " + to_string(montant) + " € sur Compte Courant — Solde : " + to_string(cCourant.GetSolde()) + " €");
  }

  // _______CAS DU COMPTE DE DÉPART PEL__________
  if (choix_depart == 3)
  {
    soldeactuel = cPel.GetSolde();
    if (soldeactuel - montant < 0)
    {
      cout << "---Transaction impossible !" << endl;
      cout << "---Fonds insuffisants !" << endl;
      return;
    }

    cPel.SetSolde(soldeactuel - montant);
    soldeactuel = cCourant.GetSolde();
    cCourant.SetSolde(soldeactuel + montant);

    CreerLog("pel", "courant", "Virement interne : débit de " + to_string(montant) + " € du PEL — Solde : " + to_string(cPel.GetSolde()) + " €");
    CreerLog("pel", "courant", "Virement interne : crédit de " + to_string(montant) + " € sur Compte Courant — Solde : " + to_string(cCourant.GetSolde()) + " €");
  }
}

// Surcharge opérateur =
Client &Client::operator=(const Client &copie)
{
  if (this != &copie)
  {
    nom = copie.nom;
    prenom = copie.prenom;
    dob = copie.dob;
    ID = copie.ID;
    cAss = copie.cAss;
    cCourant = copie.cCourant;
    cPel = copie.cPel;
    cLivretA = copie.cLivretA;
    aCourant = copie.aCourant;
    aLivretA = copie.aLivretA;
    aPEL = copie.aPEL;
    aAssuranceVie = copie.aAssuranceVie;
  }
  return *this;
}

// Getters
string Client::GetNom() const { return nom; }
string Client::GetPrenom() const { return prenom; }
Date Client::GetDOB() const { return dob; }
int Client::GetID() const { return ID; }

// Setters
void Client::SetNom()
{
  cout << "Entrez le nouveau nom : ";
  cin >> nom;
}

void Client::SetPrenom()
{
  cout << "Entrez le nouveau prénom : ";
  cin >> prenom;
}
string Client::GetDossier() const
{
  return dossier;
}

int Client::GetSolde() const
{
  return cCourant.GetSolde() + cAss.GetSolde() + cPel.GetSolde() + cLivretA.GetSolde();
}

void Client::SetDOB()
{
  dob.SetDate();
}

void Client::SetID(int newID)
{
  ID = newID;
}

// Fonctions
void Client::ModifierClient()
{
  cout << "Modification du client :" << endl;

  cout << "Nouveau nom : ";
  cin >> nom;

  cout << "Nouveau prénom : ";
  cin >> prenom;

  int j, m, a;
  char slash;
  do
  {
    cout << "Nouvelle date de naissance (jj/mm/aaaa) : ";
    cin >> j >> slash >> m >> slash >> a;
    if (j < 1 || j > 31 || m < 1 || m > 12 || a < 1900 || a > 2025)
    {
      cout << "\033[31mDate invalide. Veuillez recommencer.\033[0m" << endl;
    }
  } while (j < 1 || j > 31 || m < 1 || m > 12 || a < 1900 || a > 2025);
  dob = Date(j, m, a);
  cout << "\033[32mClient modifié avec succès.\033[0m" << endl;
}

Client Client::SaisirClient() // ###############
{
  cout << "Entrez le nom : ";
  cin >> this->nom;
  cout << "Entrez le prénom : ";
  cin >> this->prenom;
  cin >> this->dob;
  return (*this);
}

// Ouverture des comptes

void Client::OuvrirCourant()
{
  if (!aCourant)
  {
    aCourant = true;

    double montantInitial;
    double montantDecouvert;

    cout << "Compte Courant ouvert." << endl;

    cCourant.SetDecouvertAuto();
    if (cCourant.GetDecouvertAuto())
    {
      cout << "Entrez le montant de découvert autorisé : ";
      cin >> montantDecouvert;
      cCourant.SetDecouvert(montantDecouvert);
    }
    else
    {
      cCourant.SetDecouvert(0);
    }
    cout << "Découvert autorisé à : " << cCourant.GetDecouvert() << " €" << endl;
    cout << "Entrez un montant initial à déposer sur le Compte Courant : ";
    cin >> montantInitial;
    cCourant.SetSolde(montantInitial);
    // Création du fichier de log
    string cheminFichier = dossier + "/courant.txt";
    ofstream courantFile(cheminFichier);
    courantFile.close();
    string message = "Ouverture du Compte Courant en " + to_string(cCourant.GetAnneeOuv());
    CreerLog("courant", "courant", message);
    cout << "Fichier " << cheminFichier << " créé." << endl;
  }
  else
  {
    cout << "Vous avez déjà un Compte Courant ouvert." << endl;
  }
}

void Client::OuvrirLivretA()
{
  if (!aLivretA)
  {
    aLivretA = true;
    double montantInitial;
    cout << "Livret A ouvert." << endl;
    cout << "Entrez un montant initial à déposer : ";
    cin >> montantInitial;
    cLivretA.SetSolde(montantInitial);
    string cheminFichier = dossier + "/livretA.txt";
    ofstream livretFile(cheminFichier);
    livretFile.close();
    string message = "Ouverture du Livret A en " + to_string(cLivretA.GetAnneeOuv());
    CreerLog("livretA", "livretA", message);
    cout << "Fichier " << cheminFichier << " créé." << endl;
  }
  else
  {
    cout << "Livret A déjà ouvert." << endl;
  }
}

void Client::OuvrirPEL()
{
  if (!aPEL)
  {
    aPEL = true;
    double montantInitial;
    cout << "Compte PEL ouvert." << endl;
    cout << "Entrez un montant initial à déposer sur le PEL : ";
    cin >> montantInitial;
    cPel.SetSolde(montantInitial);
    string cheminFichier = dossier + "/pel.txt";
    ofstream pelFile(cheminFichier);
    pelFile.close();
    string message = "Ouverture du PEL en " + to_string(cPel.GetAnneeOuv());
    CreerLog("pel", "pel", message);

    cout << "Fichier " << cheminFichier << " créé." << endl;
  }
  else
  {
    cout << "Vous avez déjà un PEL ouvert." << endl;
  }
}

void Client::OuvrirAss()
{
  if (!aAssuranceVie)
  {
    aAssuranceVie = true;
    double montantInitial;

    cout << "Assurance Vie ouverte." << endl;
    cout << "Entrez un montant initial à déposer : ";
    cin >> montantInitial;

    cAss.SetSolde(montantInitial);
    string cheminFichier = dossier + "/ass.txt";
    ofstream assFile(cheminFichier);
    assFile.close();
    string message = "Ouverture de l'Assurance Vie en " + to_string(cAss.GetAnneeOuv());
    CreerLog("ass", "ass", message);
    cout << "Fichier " << cheminFichier << " créé." << endl;
  }
  else
  {
    cout << "Assurance Vie déjà ouverte." << endl;
  }
}

// Fermeture des comptes
void Client::FermerCourant()
{
  if (cCourant.GetSolde() != 0)
  {
    double soldefin = cCourant.GetSolde();
    cout << "Solde du compte courant : " << soldefin << " €." << endl;
    cout << "Votre solde va être transféré sur le Compte Courant." << endl;
    cout << "Retrait du solde en cours..." << endl;

    DebiterCourant(soldefin);
    aCourant = false;

    // Nouveau solde courant après transfert
    double newSolde = cCourant.GetSolde();

    // Log fermeture Compte Courant
    string message =
        "Fermeture du Compte Courant : solde transféré de " + to_string(soldefin) + " €. Nouveau solde Courant = " + to_string(newSolde) + " €.";
    CreerLog("courant", "courant", message);
  }
  else
  {
    aCourant = false;
  }

  // Suppression du fichier
  string cheminFichier = dossier + "/courant.txt";
  string commande = "rm \"" + cheminFichier + "\"";
  system(commande.c_str());

  cout << "Compte Courant fermé et fichier supprimé." << endl;
}

void Client::FermerLivretA()
{
  if (cLivretA.GetSolde() != 0)
  {
    double soldeA = cLivretA.GetSolde();
    cout << "Solde du Livret A : " << soldeA << " €." << endl;
    cout << "Votre solde va être transféré sur le Compte Courant." << endl;
    cout << "Retrait du solde en cours..." << endl;

    cLivretA.SetSolde(0);
    cCourant.SetSolde(cCourant.GetSolde() + soldeA);
    aLivretA = false;

    // Nouveau solde courant après transfert
    double newSolde = cCourant.GetSolde();

    // Log fermeture Livret A
    string message =
        "Fermeture du Livret A : transfert de " + to_string(soldeA) + " € vers Compte Courant. Nouveau solde Courant = " + to_string(newSolde) + " €.";
    CreerLog("livretA", "courant", message);
  }
  else
  {
    aLivretA = false;
  }

  // Suppression du fichier
  string cheminFichier = dossier + "/livretA.txt";
  string commande = "rm \"" + cheminFichier + "\"";
  system(commande.c_str());

  cout << "Livret A fermé et fichier supprimé." << endl;
}

void Client::FermerPEL()
{
  if (cPel.GetSolde() != 0)
  {
    double soldePEL = cPel.GetSolde();
    cout << "Solde du PEL : " << soldePEL << " €." << endl;
    cout << "Votre solde va être transféré sur le Compte Courant." << endl;
    cout << "Retrait du solde en cours..." << endl;

    cPel.SetSolde(0);
    cCourant.SetSolde(cCourant.GetSolde() + soldePEL);
    aPEL = false;

    // Nouveau solde courant après transfert
    double newSolde = cCourant.GetSolde();

    // Log fermeture PEL
    string message =
        "Fermeture du PEL : transfert de " + to_string(soldePEL) + " € vers Compte Courant. Nouveau solde Courant = " + to_string(newSolde) + " €.";
    CreerLog("pel", "courant", message);
  }
  else
  {
    aPEL = false;
  }

  // Suppression du fichier
  string cheminFichier = dossier + "/pel.txt";
  string commande = "rm \"" + cheminFichier + "\"";
  system(commande.c_str());

  cout << "PEL fermé et fichier supprimé." << endl;
}

void Client::FermerAss()
{
  if (cAss.GetSolde() != 0)
  {
    double soldeAss = cAss.GetSolde();
    cout << "Solde de l'Assurance Vie : " << soldeAss << " €." << endl;
    cout << "Votre solde va être transféré sur le Compte Courant." << endl;
    cout << "Retrait du solde en cours..." << endl;

    cAss.SetSolde(0);
    cCourant.SetSolde(cCourant.GetSolde() + soldeAss);
    aAssuranceVie = false;

    // Nouveau solde courant après transfert
    double newSolde = cCourant.GetSolde();

    // Log fermeture Assurance Vie
    string message =
        "Fermeture de l'Assurance Vie : transfert de " + to_string(soldeAss) + " € vers Compte Courant. Nouveau solde Courant = " + to_string(newSolde) + " €.";
    CreerLog("ass", "courant", message);
  }
  else
  {
    aAssuranceVie = false;
  }

  // Suppression du fichier
  string cheminFichier = dossier + "/ass.txt";
  string commande = "rm \"" + cheminFichier + "\"";
  system(commande.c_str());

  cout << "Assurance Vie fermée et fichier supprimé." << endl;
}

// Surcharge opérateur <<
ostream &operator<<(ostream &out, const Client &client)
{
  bool aucunCompte = true;
  cout << "⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧" << endl;
  cout << RED << "ID: " << RESET << client.GetID() << endl;
  cout << RED << "Nom: " << RESET << client.GetNom() << endl;
  cout << RED << "Prénom: " << RESET << client.GetPrenom() << endl;
  cout << RED << "Date de naissance: " << RESET << client.GetDOB() << endl;
  cout << RED << "Comptes ouverts: " << RESET << endl;
  cout << RED << setw(17) << "  Solde Total: " << RESET << client.GetSolde() << " €" << endl;
  if (client.aAssuranceVie)
  {
    cout << RED << setw(17) << "  Assurance: " << RESET << client.cAss.GetSolde() << endl;
    aucunCompte = false;
  }
  if (client.aCourant)
  {
    cout << RED << setw(17) << "  Courant: " << RESET << client.cCourant.GetSolde() << " €" << endl;
    aucunCompte = false;
  }
  if (client.aLivretA)
  {
    cout << RED << setw(17) << "  LivretA: " << RESET << client.cLivretA.GetSolde() << " €" << endl;
    aucunCompte = false;
  }
  if (client.aPEL)
  {
    cout << RED << setw(17) << "  PEL: " << RESET << client.cPel.GetSolde() << " €" << endl;
    aucunCompte = false;
  }

  if (aucunCompte)
  {
    out << "Aucun compte ouvert." <<endl;
  }
  out << "⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧⛧" << endl;
  return out;
}
// istream &operator>>(istream &in, Client &client)
// {
//   cout << "Entrez le nom : ";
//   in >> client.nom;

//   cout << "Entrez le prénom : ";
//   in >> client.prenom;

//   in >> client.dob;
//   client.CreateDirectory();
//   // Choix des comptes à ouvrir
//   char choix;

//   cout << "Voulez-vous ouvrir un compte Courant ? (o/n) : ";
//   cin >> choix;
//   if (choix == 'o' || choix == 'O')
//   {
//     client.OuvrirCourant();
//   }

//   cout << "Voulez-vous ouvrir un Livret A ? (o/n) : ";
//   cin >> choix;
//   if (choix == 'o' || choix == 'O')
//   {
//     client.OuvrirLivretA();
//   }

//   cout << "Voulez-vous ouvrir un PEL ? (o/n) : ";
//   in >> choix;
//   if (choix == 'o' || choix == 'O')
//   {
//     client.OuvrirPEL();
//   }

//   cout << "Voulez-vous ouvrir une Assurance Vie ? (o/n) : ";
//   in >> choix;
//   if (choix == 'o' || choix == 'O')
//   {
//     client.OuvrirAss();
//   }

//   return in;
// }

istream &operator>>(istream &in, Client &client)
{
  cout << "Entrez le nom : ";
  in >> client.nom;

  cout << "Entrez le prénom : ";
  in >> client.prenom;

  in >> client.dob;
  client.CreateDirectory();
  // Choix des comptes à ouvrir
  char choix;

  cout << "Voulez-vous ouvrir un compte Courant ? (o/n) : ";
  cin >> choix;

  // vérif de la saisie
  while (!((choix == 'O') || (choix == 'o') || (choix == 'N') || (choix == 'n')))
  {
    cout << REDBLINK << "-- Saisie invalide !" << endl;
    cout << RESET << "Entrez O ou N" << endl;
    cin >> choix;
  }

  if (choix == 'o' || choix == 'O')
  {
    client.OuvrirCourant();
  }

  cout << "Voulez-vous ouvrir un Livret A ? (o/n) : ";
  cin >> choix;

  // vérif de la saisie
  while (!((choix == 'O') || (choix == 'o') || (choix == 'N') || (choix == 'n')))
  {
    cout << REDBLINK << "-- Saisie invalide !" << endl;
    cout << RESET << "Entrez O ou N" << endl;
    cin >> choix;
  }
  if (choix == 'o' || choix == 'O')
  {
    client.OuvrirLivretA();
  }

  cout << "Voulez-vous ouvrir un PEL ? (o/n) : ";
  cin >> choix;

  // vérif de la saisie
  while (!((choix == 'O') || (choix == 'o') || (choix == 'N') || (choix == 'n')))
  {
    cout << REDBLINK << "-- Saisie invalide !" << endl;
    cout << RESET << "Entrez O ou N" << endl;
    cin >> choix;
  }
  if (choix == 'o' || choix == 'O')
  {
    client.OuvrirPEL();
  }

  cout << "Voulez-vous ouvrir une Assurance Vie ? (o/n) : ";
  cin >> choix;

  // vérif de la saisie
  while (!((choix == 'O') || (choix == 'o') || (choix == 'N') || (choix == 'n')))
  {
    cout << REDBLINK << "-- Saisie invalide !" << endl;
    cout << RESET << "Entrez O ou N" << endl;
    cin >> choix;
  }
  if (choix == 'o' || choix == 'O')
  {
    client.OuvrirAss();
  }

  return in;
}


void Client::DebiterCourant(double montant)
{
  if (aCourant)
  {
    if (cCourant.Debiter(montant))
    {
      string message = "Débit de " + to_string(montant) + " € du Compte Courant — Solde : " + to_string(cCourant.GetSolde()) + " €";
      CreerLog("courant", "courant", message);
    }
    else
      cout << "Solde insuffisant ou découvert non autorisé" << endl;
  }
  else
  {
    cout << "Erreur : Compte Courant non disponible ou solde insuffisant." << endl;
  }
}

void Client::CrediterCourant(double montant)
{
  if (aCourant)
  {
    cCourant.Crediter(montant);
    string message = "Crédit de " + to_string(montant) + "€ sur Compte Courant — Solde : " + to_string(cCourant.GetSolde()) + "€";
    CreerLog("courant", "courant", message);
  }
  else
  {
    cout << "Erreur : Compte Courant non ouvert." << endl;
  }
}

void Client::CreerLog(const string &compteEmetteur, const string &compteDestinataire, const string &message)
{
  // Global
  ofstream globalFile(dossier + "/global.txt", ios::app);
  globalFile << message << endl;
  globalFile.close();

  // Log compte qui emet la transac
  ofstream emetteurFile(dossier + "/" + compteEmetteur + ".txt", ios::app);
  emetteurFile << message << endl;
  emetteurFile.close();

  // Log compte qui recoit la transac
  if (compteEmetteur != compteDestinataire)
  {
    ofstream destinataireFile(dossier + "/" + compteDestinataire + ".txt", ios::app);
    destinataireFile << message << endl;
    destinataireFile.close();
  }
}

void Client::LireGlobal() const
{
  int Numero = 0;
  ifstream globalFile(dossier + "/global.txt", ios::in);
  string ligne;
  while (getline(globalFile, ligne))
  {
    cout << Numero << " : " << ligne << endl;
    Numero++;
  }
}

void Client::LireGlobal10() const
{
  ifstream globalFile(dossier + "/global.txt", ios::in);
  vector<string> lignes;
  string ligne;
  while (getline(globalFile, ligne))
  {
    lignes.push_back(ligne);
  }
  int debut = (lignes.size() > 10) ? lignes.size() - 10 : 0;
  for (size_t i = debut; i < lignes.size(); ++i)
  {
    cout << i << " : " << lignes[i] << endl;
  }
}

//Conversion
string Client::ToString(){
  return this->nom + ";" + this->prenom + ";" + this->dob.ToString() + ";" + to_string(this->ID) + ";" + /*ASS, Courant, PeL, LivretA*/  to_string(this->aCourant) + ";" + to_string(this->aLivretA) + ";" + to_string(this->aPEL) + ";" + to_string(this->aAssuranceVie) + ";" + this->cAss.ToString() + ";" + this->cCourant.ToString() + ";" + this->cPel.ToString() + ";" + this->cLivretA.ToString() + "\n";
}

//Get

  //Get ACompte
  bool Client::GetaCourant(){
    return this->aCourant;
  }
  bool Client::GetaLivretA(){
    return this->aLivretA;
  }
  bool Client::GetaPEL(){
    return this->aPEL;
  }
  bool Client::GetaAssuranceVie(){
    return this->aAssuranceVie;
  }

/* Pour Tiny pour supprimer le log et le dossier quand tu supprimes le client

cout << "\nSuppression du dossier client et du fichier global" << endl;
    string dossier = client1.GetDossier();
    // rm -rf <dossier>
    string cmd = "rm -rf \"" + dossier + "\"";
    system(cmd.c_str());


*/
