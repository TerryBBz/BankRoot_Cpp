// Tristan 🔥

#include <iostream>
#include <string>
using namespace std;

#include "compte.h"

Compte::Compte(double solde, double decouvert, double tauxInteret, double plafond, int anneOuverture, string iban, bool actif, bool decouvertAutorise)
{
    // cerr << "\033[33m" << "Constructeur du compte " << long(this) << "\033[0m" << endl;
    this->solde = solde;
    this->decouvert = decouvert;
    this->tauxInterets = tauxInteret;
    this->plafond = plafond;
    this->anneeOuverture = anneOuverture;
    this->iban = iban;
    this->actif = actif;
    this->decouvertAutorise = decouvertAutorise;
}

Compte::~Compte()
{
    // cerr << "\033[33m" << "Destruction du compte " << long(this)  << "\033[0m" << endl;
}

Compte::Compte(const Compte &other)
{
    this->solde = other.solde;
    this->decouvert = other.decouvert;
    this->tauxInterets = other.tauxInterets;
    this->plafond = other.plafond;
    this->anneeOuverture = other.anneeOuverture;
    this->iban = other.iban;
    this->actif = other.actif;
    this->decouvertAutorise = other.decouvertAutorise;

    /* Test */
    // cerr << "\033[33m" << "Constructeur par copie de compte " << long(this)  << "\033[0m" << endl;
}

ostream &operator<<(ostream &out, const Compte &obj)
{

    string afficherDecouvert;
    if (obj.decouvertAutorise)
    {
        afficherDecouvert = "Autorisé";
    }
    else
    {
        afficherDecouvert = "Non autorisé";
    }

    /* ----- DEBUT DE L'AFFICHAGE ----- */
    out << "\033[1;31m" << "SOLDE : " << "\033[0m";
    out << obj.solde << " €" << endl;

    out << "\033[1;31m" << "DÉCOUVERT : " << "\033[0m";
    out << afficherDecouvert << endl;

    if (obj.decouvertAutorise) // Si le découvert est autorisé alors l'afficher
    {
        out << "\033[1;31m" << "MONTANT DU DECOUVERT AUTORISÉ : " << "\033[0m";
        out << obj.decouvert << " €" << endl;
    }

    out << "\033[1;31m" << "TAUX D'INDERET SUR LE COMPTE : " << "\033[0m";
    out << obj.tauxInterets << endl;

    out << "\033[1;31m" << "PLAFOND : " << "\033[0m";
    out << obj.plafond << " €" << endl;

    out << "\033[1;31m" << "ANNÉE D'OUVERTURE DU COMPTE : " << "\033[0m";
    out << obj.anneeOuverture << endl;

    out << "\033[1;31m" << "IBAN : " << "\033[0m";
    out << obj.iban << endl;

    // cerr << "\033[1;31m" << "Erreur critique : Fichier non trouvé !" << "\033[0m" << endl;

    return out;
}

bool Compte ::VerifierSolde(double montantTransaction)
{ // ⚠️ Modification du prototype

    /* DESCRIPTION :
        0. Faire le calcul du solde apres la transaction demandée.
        1. Si le solde reste positif, renvoyer 1
        2. Si le solde est négatif, regarder si découvert est autorisé
            3. Si oui, on est dans un compte courant, regarder si il ne depasse pas le découve
            rt max
                4.Si il le depasse appeler transaction (-8€) vers le compte de la banque renvoyer 1
                5.Sinon rien. renvoyer 1
            6. Si non la transaction est interdite, renvoyer 0
    */

    double soldeApresTransaction = 0;
    soldeApresTransaction = solde - montantTransaction;

    if (soldeApresTransaction > 0)
    { // Si le solde est superieur apres la transaction a zero return 1
        cout << GREEN << "Succès : L'opération s'est déroulée sans erreur." << RESET << endl;
        return 1;
    }

    else
    { // Cas ou le solde apres transaction est négatif
        if (decouvertAutorise)
        { // Si on a le droit au decouvert on est sur un compte courant
            if (soldeApresTransaction < (decouvert * -1))
            {
                cout << REDBLINK << "Attention : La transaction déoasse votre découvert autorisé -> AGIO" << RESET << endl;
                return 0;
            } // Renvoi   si le solde apres transaction est supérieur au découvert autorisé
            else
            {
                cout << GREEN << "Succès : La transaction s'est déroulée sans erreur." << RESET << endl;
                return 1;
            }
        }
        else
        {
            cout << GREEN << "Succès : La transaction s'est déroulée sans erreur." << RESET << endl;
            return 1;
        }
    }
    return 1;
}
