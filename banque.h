#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "client.h"

#ifndef BANQUE_H
#define BANQUE_H

using namespace std;

class Banque
{
private:
    string nom;     // Nom de la banque
    double capital; // le capital de la banque pour toute les transactions
    int annee;      // Année en cours
    int compteId;   // Total passage client banque
protected:
    vector<Client> tabClients; // C’est un tableau dynamique qui regroupe tous les clients de la banque.

public:
    // Constructeur par defaut avec paramètres
    Banque(string nom = "BankRoot", double capital = 1000000, int annee = 2025, int compteId = 0, vector<Client> tabClients = {});

    // Constructeur par copie
    Banque(const Banque &copie);

    // Destructeur
    ~Banque();

    // Opérateur d'affectation
    Banque &operator=(const Banque &banque);

    // Opérateurs de flux
    friend ostream &operator<<(ostream &out, const Banque &banque);
    friend istream &operator>>(istream &in, Banque &banque);

    // Getters et Setters
    string GetNom() const;     // Permet d’obtenir le nom de la banque
    double GetCapital() const; // Permet d’obtenir  le capital de la banque
    int GetAnnee() const;      // Permet d’obtenir l’année en cours
    int GetCompteId() const;   // Permet d'obtenir le compter d'id

    void SetNom(string nom);         // Permete de modifier le nom de la  banque
    void SetCapital(double montant); // Permet de modifier le capital de la banque
    void SetAnnee(int an);           // Permet de modifier l’année en cours
    void SetCompteId(int n);         // Permet de modifier le compter d'id

    // Fonctions
    Client SaisirClient();                                      // Saisir un client
    Client SaisirClientPartiel();                               // Saisir un client mais que les infos sans les comptes #########################
    int GetClientId(const Client &client) const;                // par client(Nom, Prenom, Date)→Return l’ID du client
    int GetClientIndex(const Client &client) const;             // par client(Nom, Prenom, Date)→Return l’Index du client
    int GetClientIndex(int clientId) const;                     // par son ID→return index
    Client &GetClient(int index);                               // Renvoie un objet client par son index
    void AjouterClient(Client &client);                         // “PushBack” | créer dossier client
    void PasserAnnee();                                         // passe à l'année suivante et fais toutes les vérifications nécessaires.
    void VirementExterne(Client &clientActuel, double montant); // permet de virer de l'argent entre deux compte courants de clients différents                             // passe à l'année suivante et fais toutes les vérifications nécessaires.
    void AfficherTabClients();
    void AfficherTabClients(bool isPrivate);

    void SupprimerClient(int clientId); // Supprime un client grace a son ID
    int GetNombreClient() const;        // Return le nombre de client dans la banque
    void IncCompteId();                 // Incrémente le compteur d’id

    // Gestion de donnée
    void SaveBanque();
    void LoadBanque();
};
#endif