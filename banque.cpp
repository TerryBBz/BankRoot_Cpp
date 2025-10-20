#include "banque.h"
#include <sstream>
#pragma region // Constructeurs

using namespace std;

//  Constructeur par défaut avec paramètre
Banque::Banque(string nom, double capital, int annee, int compteId, vector<Client> tabClients) : nom(nom), capital(capital), annee(annee), compteId(compteId), tabClients(tabClients)
{
#ifdef DEBUG
    cout << GREEN << "Constructeur Banque par défaut et paramètres " << (long)this << RESET << endl;
#endif
}

// Constructeur par copie
Banque::Banque(const Banque &copie) : nom(copie.nom), capital(copie.capital), annee(copie.annee), compteId(copie.compteId), tabClients(copie.tabClients)
{
#ifdef DEBUG
    cout << GREEN << "Constructeur Banque par copie " << (long)this << RESET << endl;
#endif
}

// Destructeur
Banque::~Banque()
{
#ifdef DEBUG
    cout << RED << "Destructeur Banque " << (long)this << RESET << endl;
#endif
}
#pragma endregion

#pragma region // Opérateurs
// Opérateur d'affectation
Banque &Banque::operator=(const Banque &banque)
{
    this->nom = banque.nom;
    this->capital = banque.capital;
    this->annee = banque.annee;
    this->compteId = banque.compteId;
    this->tabClients = banque.tabClients;
    return (*this);
}

// Friends
//  Opérateur de sortie
ostream &operator<<(ostream &out, const Banque &banque)
{
    out << "Banque: " << banque.nom << endl;
    out << "Capital: " << banque.capital << endl;
    out << "Année: " << banque.annee << endl;
    out << "Nombre client: " << banque.GetNombreClient() << endl;
    return out;
}

// Opérateur d'entrée
istream &operator>>(istream &in, Banque &banque)
{
    cout << "Entrez le nom de la banque : " << endl;
    in >> banque.nom;
    cout << "Entrez le capital : " << endl;
    in >> banque.capital;
    cout << "Entrez l'année en cours: (Format: AAAA)" << endl;
    in >> banque.annee;
    return in;
}
#pragma endregion

#pragma region // Getters et Setters
// Permet d’obtenir le nom de la banque
string Banque::GetNom() const
{
    return this->nom;
}

// Permet d’obtenir  le capital de la banque
double Banque::GetCapital() const
{
    return this->capital;
}

// Permet d’obtenir l’année en cours
int Banque::GetAnnee() const
{
    return this->annee;
}

// // Permet d’obtenir le nombre de client{
// int Banque::GetNbrClient() const
// {
//     return tabClients.size();
// }

// Permet d'obtenir le compter d'id
int Banque::GetCompteId() const
{
    return this->compteId;
}

// Permete de modifier le nom de la  banque
void Banque::SetNom(string nom)
{
    this->nom = nom;
}

// Permet de modifier le capital de la banque
void Banque::SetCapital(double montant)
{
    this->capital = montant;
}

// Permet de modifier l’année en cours
void Banque::SetAnnee(int an)
{
    this->annee = an;
}

// // Permet de modififer le nomrbe de client
// void Banque::SetNbrClient(int nbrClient)
// {
//     this->
// }

// Permet de modifier le compter d'id
void Banque::SetCompteId(int n)
{
    this->compteId = n;
}
#pragma endregion

#pragma region // Fonctions

// Saisir  un
Client Banque::SaisirClient()
{
    Client clientTmp;
    cin >> clientTmp;
    return clientTmp;
}
Client Banque::SaisirClientPartiel()
{
    Client clientTmp;
    clientTmp.SaisirClient();
    return clientTmp;
}
// Return l’ID du client
int Banque::GetClientId(const Client &client) const
{
    for (int i = 0; i < this->tabClients.size(); i++)
    {
        if (client.GetNom() == tabClients[i].GetNom() && client.GetPrenom() == tabClients[i].GetPrenom() && client.GetDOB() == tabClients[i].GetDOB())
        {
#ifdef DEBUG
            cout << GREEN << "Client trouvé" << RESET << endl;
#endif
            return tabClients[i].GetID();
        }
    }
#ifdef DEBUG
    cout << RED << "Client non trouvé" << RESET << endl;
#endif
    return -1;
}
// Return l’Index du clientint
int Banque::GetClientIndex(const Client &client) const
{

    for (int i = 0; i < this->tabClients.size(); i++)
    {
        if (client.GetNom() == tabClients[i].GetNom() && client.GetPrenom() == tabClients[i].GetPrenom() && client.GetDOB() == tabClients[i].GetDOB())
        {
#ifdef DEBUG
            cout << GREEN << "Client trouvé" << RESET << endl;
#endif
            return i;
        }
    }
#ifdef DEBUG
    cout << RED << "Client non trouvé" << RESET << endl;
#endif
    return -1;
}
// “PushBack” | créer dossier client
void Banque::AjouterClient(Client &client)
{
    compteId += 1;
    client.SetID(this->compteId);
    this->tabClients.push_back(client);
    // client.CreateDirectory();
    this->SaveBanque();
}
// par son ID→return index
int Banque::GetClientIndex(int clientId) const
{
    for (int i = 0; i < this->tabClients.size(); i++)
    {
        if (clientId == tabClients[i].GetID())
        {
#ifdef DEBUG
            cout << GREEN << "Client trouvé" << RESET << endl;
#endif
            return i;
        }
    }

#ifdef DEBUG
    cout << RED << "Client non trouvé" << RESET << endl;
#endif
    return -1;
}
// Renvoie un objet client par son index
Client &Banque::GetClient(int index)
{

    return this->tabClients[index];
}
// Supprime un client grace a son ID
void Banque::SupprimerClient(int clientId)
{
    int indice = GetClientIndex(clientId);

    if (indice)
    {
        // tabClients[indice].DeleteFiles();
        for (int i = indice; i < tabClients.size() - 1; i++)
        {
            tabClients[i] = tabClients[i + 1];
        }
    }
    cout << "Client supprimé!!!" << endl;
    tabClients.resize(tabClients.size() - 1);
}
// Retourne le nombre de client dans la banque
int Banque::GetNombreClient() const
{
    return int(tabClients.size());
}
// Incrémente le compteur d’id
void Banque::IncCompteId()
{
    this->compteId += 1;
}
void Banque::PasserAnnee()
{
    // augmentation de l'année de 1
    annee++;
    int i;
    double inter;
    double nvPourcentInt;

    // On doit maintenant verifier si les comptes des clients sont valides pour cette nouvelle année.
    //  si ce n'est pas le cas, fermer les comptes.
    //  le passage à la nouvelle année est l'occasion de distriuer les intérêts

    for (i = 0; i < tabClients.size(); i++)
    // on va parcourir tout le tableau de client.
    {

        // DISTRIBUTION DES INTÉRÊTS :

        // Pour le livret A
        inter = tabClients[i].cLivretA.CalculInterets();
        // on ajoute les intérêts calculés au solde du compte
        tabClients[i].cLivretA.SetSolde(tabClients[i].cLivretA.GetSolde() + inter);

        // Pour le PEL
        inter = tabClients[i].cPel.CalculInterets();
        // on ajoute les intérêts calculés au solde du compte
        tabClients[i].cPel.SetSolde(tabClients[i].cPel.GetSolde() + inter);

        // Pour l'Assurance vie
        inter = tabClients[i].cAss.CalculInterets();
        // on ajoute les intérêts calculés au solde du compte
        tabClients[i].cAss.SetSolde(tabClients[i].cAss.GetSolde() + inter);

        // DÉBUT DE VÉRIFICATION DES COMPTES.

        // le compte pel doit être fermé si il a été crée depuis huit ans
        if (tabClients.at(i).cPel.GetAnneeOuv() + 8 < annee)
        {
            // la fonction s'occupe de toutes les opération nécessaires.
            tabClients[i].FermerPEL();
        }
        // le compte assurance vie autorise les retraits au bout de 7 ans.
        if (tabClients.at(i).cAss.GetAnneeOuv() + 7 < annee)
        {
            // on autorise maintenant les retraits
            tabClients[i].cAss.AutoriserRetrait();
        }

        // POUR TOUS LES CLIENTS ON VA AUSSI MODIFIER LES TAUX D'INTÉRÊTS

        cout << "Quel est le nouveau taux d'intérêts du livret Apour l'année " << annee << " ?" << endl;
        cin >> nvPourcentInt;
        tabClients[i].cLivretA.SetTauxInt(nvPourcentInt);

        cout << "Quel est le nouveau taux d'intérêts du PEL pour l'année " << annee << " ?" << endl;
        cin >> nvPourcentInt;
        tabClients[i].cPel.SetTauxInt(nvPourcentInt);

        cout << "Quel est le nouveau taux d'intérêts de l'assurance vie pour l'année " << annee << " ?" << endl;
        cin >> nvPourcentInt;
        tabClients[i].cAss.SetTauxInt(nvPourcentInt);
    }
}

// void Banque::AfficherTabClients()
// {
//     cout << RED << "Voici la liste des clients actuellement : " << RESET << endl;
//     for (int i = 0; i < tabClients.size(); i++)
//     {
//         cout << "   client " << i + 1 << ": " << tabClients[i].GetNom() << tabClients[i].GetPrenom() << tabClients[i].GetDOB() << endl;
//     }
    
// }

void Banque::AfficherTabClients(){


  cout << "╔═════════════════════════════╗" << endl;
  cout << "║"<< RED <<" BANK: "<< RESET << left << setw(22) << this->GetNom() << "║" << endl;
  cout << "║-----------------------------║" << endl;
  cout << "║"<< RED <<" CAPITAL: "<< RESET << fixed << right << setw(17) << int(this->GetCapital()) << "€ ║                                                ╔═══════════════╗" << endl;
  cout << "║"<< RED <<" TOTAL CLIENT: "<< RESET << right << setw(13) << this->GetNombreClient() << " ║                                                ║    Comptes    ║" << endl;
  cout << "╠═════════════════════════════╩════════════════════════════════════════════════╣               ║" << endl;
  cout << "║   ID   | NOM                | PRENOM             | NAISSANCE | Solde         ║ C | P | L | A ║ " << endl;
  cout << "╠══════════════════════════════════════════════════════════════════════════════╬═══════════════╣" << endl;
  for (int i = 0; i < this->GetNombreClient(); i++)
  {
    cout << "║ " << right << setw(6) << this->GetClient(i).GetID() << "   " << left << setw(18) << this->GetClient(i).GetNom() << "   " << left << setw(18) << this->GetClient(i).GetPrenom() << "   "<< left << setw(12) << this->GetClient(i).GetDOB().ToString() << "   " << right << setw(9) << this->GetClient(i).GetSolde() << "€ ║ " << (this->GetClient(i).GetaCourant() ? "X" : " ") << "   " << (this->GetClient(i).GetaPEL() ? "X" : " " ) << "   " << (this->GetClient(i).GetaLivretA() ? "X" : " ") << "   " << (this->GetClient(i).GetaLivretA() ? "X" : " ") << " ║" << endl;
  }

  cout << "╚══════════════════════════════════════════════════════════════════════════════╩═══════════════╝" << endl;
}

void Banque::AfficherTabClients(bool isPrivate){
  cout << "╔═════════════════════════════╗" << endl;
  cout << "║"<< RED <<" TOTAL CLIENT: "<< RESET << right << setw(13) << this->GetNombreClient() << " ║"<< endl;
  cout << "╠═════════════════════════════╩═════════════════════════════════╗" << endl;
  cout << "║   ID   | NOM                | PRENOM             | NAISSANCE  ║" << endl;
  cout << "╠═══════════════════════════════════════════════════════════════╣" << endl;
  for (int i = 0; i < this->GetNombreClient(); i++)
  {
    cout << "║ " << right << setw(6) << this->GetClient(i).GetID() << "   " << left << setw(18) << this->GetClient(i).GetNom() << "   " << left << setw(18) << this->GetClient(i).GetPrenom() << "   "<< left << setw(10)<< this->GetClient(i).GetDOB().ToString() << " ║" << endl;
  }

  cout << "╚═══════════════════════════════════════════════════════════════╝" << endl;
}

void Banque::VirementExterne(Client &clientActuel, double montant)
{
    Client clientACherhcher;
    int indexdansvector;

    cout << "-- Vers quel client voulez-vous virer de l'argent ?" << endl;
    // avec un nom et prénom on trouve la personne qui va recevoir l'argent
    clientACherhcher = SaisirClientPartiel();
    indexdansvector = GetClientIndex(clientACherhcher);
    // je sais maintenant où se trouve le destinataire.

    // je debite le compte du client actuel :
    clientActuel.DebiterCourant(montant);

    // je crédite le compte du destinataire.
    tabClients[indexdansvector].CrediterCourant(montant);
}

// gestion de donnée
void Banque::SaveBanque()
{
    ofstream file("banque.csv");

    if (file)
    {
        for (int i = 0; i < this->GetNombreClient(); i++)
        {
            file << this->GetClient(i).ToString();
        }
        file.close();
    }
}

void Banque::LoadBanque()
{

    ifstream file("banque.csv");
    if (file)
    {
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string id, nom, prenom, date, c, l, p, a, solde, iban, decouvertAutorise, tauxInteret, anneOuverture, plafond, depotPossible;

            getline(ss, nom, ';');
            getline(ss, prenom, ';');
            getline(ss, date, ';');

            stringstream sDate(date);
            string j, m, an;
            getline(sDate, j, '/');
            getline(sDate, m, '/');
            getline(sDate, an);
            //cout<<  j<< m << an<< endl;
            getline(ss, id, ';');
            getline(ss, c, ';');
            getline(ss, l, ';');
            getline(ss, p, ';');
            getline(ss, a, ';');
            // string double solde, string iban, double decouvertAutorise, double tauxInteret, int anneOuverture, double plafond;
            getline(ss, solde, ';');
            getline(ss, iban, ';');
            getline(ss, decouvertAutorise, ';');
            getline(ss, tauxInteret, ';');
            getline(ss, anneOuverture, ';');
            getline(ss, plafond, ';');
            ASS ass = ASS(stod(solde), iban, stod(decouvertAutorise), stod(tauxInteret), stoi(anneOuverture), stod(plafond));

            getline(ss, solde, ';');
            getline(ss, iban, ';');
            getline(ss, decouvertAutorise, ';');
            getline(ss, tauxInteret, ';');
            getline(ss, anneOuverture, ';');
            getline(ss, plafond, ';');
            Courant courant = Courant(stod(solde), iban, stod(decouvertAutorise), stod(tauxInteret), stoi(anneOuverture), stod(plafond));

            getline(ss, solde, ';');
            getline(ss, iban, ';');
            getline(ss, decouvertAutorise, ';');
            getline(ss, tauxInteret, ';');
            getline(ss, anneOuverture, ';');
            getline(ss, plafond, ';');
            getline(ss, depotPossible, ';');
            PEL pel = PEL(stod(solde), iban, stod(decouvertAutorise), stod(tauxInteret), stoi(anneOuverture), stod(plafond));

            getline(ss, solde, ';');
            getline(ss, iban, ';');
            getline(ss, decouvertAutorise, ';');
            getline(ss, tauxInteret, ';');
            getline(ss, anneOuverture, ';');
            getline(ss, plafond, ';');
            LivretA livretA = LivretA(stod(solde), iban, stod(decouvertAutorise), stod(tauxInteret), stoi(anneOuverture), stod(plafond));

            Client nClient = Client(nom, prenom, Date(stoi(j), stoi(m), stoi(an)), stoi(id),
                                    ass,
                                    courant,
                                    pel,
                                    livretA,
                                    stoi(c) == 1 ? true : false, stoi(l) == 1 ? true : false, stoi(p) == 1 ? true : false, stoi(a) == 1 ? true : false);
            this->AjouterClient(nClient);
        }
    }
}

#pragma endregion
