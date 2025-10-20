//Tristan 🔥

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>

//----- FICHIER EXTERNE -----
#include "menu.h"

using namespace std;

void AfficherLogo(){
        system("clear");   
    cout << RED ; // Rouge
        cout << R"(
 ______                 _      ______                     
(____  \               | |    (_____ \                _   
 ____)  ) _____  ____  | |  _  _____) ) ___    ___  _| |_ 
|  __  ( (____ ||  _ \ | |_/ )|  __  / / _ \  / _ \(_   _)
| |__)  )/ ___ || | | ||  _ ( | |  \ \| |_| || |_| | | |_ 
|______/ \_____||_| |_||_| \_)|_|   |_|\___/  \___/   \__)

    )";

    cout << RESET; // Reset couleur
    cout << setw(58) << "By Mi-Shell Corporation ®" << endl;
    cout << "" << endl;
}

void MenuPrincipal(Banque &B){ // ✅
    //Variables tempororaire a la fonction
    Client clientTemp;
    int choix = 0;
    
    do{
        AfficherLogo();
        cout << "" << endl;
        cout << "" << endl;
        cout << "- MENU PRINCIPAL -" << endl;
        cout << "01 - AJOUTER CLIENT" << endl; // ✅
        cout << "02 - RECHERCHER CLIENT" << endl; // ✅
        cout << "03 - GERER BANQUE" << endl; // ✅
        cout << "04 - TRANSACTION" << endl; // ❌

        if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4)){
            cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
        }

        cout << "" << endl;
        cout << "Votre choix : ";
        cin >> choix;
        
    } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4));

    switch (choix){
    case 1:
        AfficherLogo();
        clientTemp = B.SaisirClient();
        B.AjouterClient(clientTemp);
        MenuPrincipal(B);
        break;
    
    case 2:
        MenuRechercherClient(B);
        break;

    case 3:
        MenuGererBanque(B);
        break;
    
    case 4:
        //MenuTransactions();
        break;

    default:
        break;
    }
}

    void MenuGererBanque(Banque &B){ // ✅

        /* - Declaration des variables utiles au menu - */
        string nom;
        string string;
        double capital;
        int choix = 0;

        do{
            AfficherLogo();
            cout << GREY << " ▶ MENU PRINCIPAL ▶ GERER BANQUE" << RESET << endl;
            cout << "" << endl;
            cout << "- MENU GERER BANQUE -" << endl;
            cout << "01 - MODIFIER NOM" << endl; // ✅
            cout << "02 - DEFINIR CAPITAL BANQUE" << endl; // ✅
            cout << "03 - AFFICHER INFO BANQUE" << endl; // ✅
            cout << "04 - ◀ RETOUR MENU PRINCIPAL" << endl; // ✅

            /* Dans le cas ou l'utilisateur ne saisis pas un choix proposé */
            if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4)){
                cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
            }

            cout << "" << endl;
            cout << "Votre choix : ";
            cin >> choix;
        } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4));
        switch (choix){

        case 1:
            AfficherLogo();
            cout << "Quel est le nouveau nom de la banque ? " << endl;
            cin >> nom;
            B.SetNom(nom);
            choix = 0;
            MenuGererBanque(B);
            break;
        
        case 2:
            AfficherLogo();
            cout << "Quel est le nouveau nouveau capital de la banque ? " << endl;
            cin >> capital;
            B.SetCapital(capital);
            choix = 0;
            MenuGererBanque(B);
            break;

        case 3:
            AfficherLogo();
            // cout << B;
            // cout << "" << endl;
            B.AfficherTabClients();
            
            cout << "" << endl;
            cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
            cin >> string;
            choix = 0;
            MenuGererBanque(B);
            break;
        
        case 4:
            MenuPrincipal(B);
            break;

        default:
            break;
        }
    }

    void MenuRechercherClient(Banque &B){ // ✅
    Client clientTemp;
    Client clientTempo;
     // Déclaration d'une variable temporaire client pour pouvoir la transmettre au menu suivants
    int choix = 0;
    char choixContinuer;
    int id;
        
        do{
            AfficherLogo();
            cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT" << RESET << endl;
            cout << "" << endl;
            cout << "- MENU RECHERCHER CLIENT -" << endl;
            cout << "01 - RECHERCHE PAR NOM" << endl; // ✅
            cout << "02 - " << GREY << "RECHERCHE PAR ID" << RESET << endl; // ❌(OPTIONEL)
            cout << "03 - ◀ RETOUR" << endl; //✅

            if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3)){
                cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
            }

            cout << "" << endl;
            cout << "Votre choix : ";
            cin >> choix;

        } while (!(choix == 1 || choix == 2 || choix == 3));

        switch (choix){
            case 1:
                int indiceClient;
                
                // /*Rechercher client par nom*/
                AfficherLogo();
                B.AfficherTabClients(true);

                indiceClient = B.GetClientIndex(B.SaisirClientPartiel()); //B.RechercherClient()
                /* Il faut coder un foncton RechercherClient qui demande la saisie sans la demande d'ouverture de compte*/

                // cout << "Indice du client = " << indiceClient << endl; //⚠️ A supprimer

                if (indiceClient == -1){    // Cas ou le client n'a pas été trouvé
                    do{
                        
                        choixContinuer = 'x';
                        cout << REDBLINK << "Le client n'a pas été trouvé. Voulez vous le créer ? (y/n)" << RESET << endl;
                        cin >> choixContinuer;

                        if (!(choix == 'x' ||choix == 'y' || choix == 'n' )){cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;}

                    } while (!(choixContinuer == 'y' || choixContinuer == 'n' ));

                    switch (choixContinuer){

                        case 'y': //Création d'un nouveau client
                            clientTempo = B.SaisirClient();
                            B.AjouterClient(clientTempo);
                            MenuPrincipal(B);
                            break;
                        
                        case 'n': //Retour au menu principal
                            MenuPrincipal(B);
                            break;
                        
                        default:
                            break;
                    }
                }
                else {                      // Le cas ou le client a été trouvé
                    
                    do{
                        choixContinuer = 'x';
                        // clientTemp = B.GetClient(indiceClient);

                        
                        cout << GREEN << "Le client a bien été trouvé, voulez vous l'afficher ? (y/n)" << RESET << endl;
                        cin >> choixContinuer;

                        if (!(choixContinuer == 'y' || choixContinuer == 'n' )){cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;}
                        
                    } while (!(choixContinuer == 'x' || choixContinuer == 'y' || choixContinuer == 'n' ));

                    switch (choixContinuer){
                        case 'y': //Affichage du client
                            MenuAfficherClient(B, B.GetClient(indiceClient)); 
                            break;
                        
                        case 'n': //Retour au menu principal
                            MenuPrincipal(B);
                            break;
                        
                        default:
                            break;
                    }
                }
                // ⚠️ Penser a sortir l'affichage de client non trouvé
                break;
            
            case 2: // Recherche du client par ID
                // MenuRechercherClient(B);

                AfficherLogo();
                B.AfficherTabClients(true);
                
                cout << "Quel client voulez vous afficher ? (ID)" << endl;
                cin >> id;
                // B.GetClient(B.GetClientIndex(id));
                MenuAfficherClient(B, B.GetClient(B.GetClientIndex(id))); 

                break;

            case 3:
                MenuPrincipal(B);
                break;

            default:
                break;
            }
    }

        void MenuAfficherClient(Banque &B, Client &C){ // ✅
            int choix = 0;
            
            do{
                AfficherLogo();
                cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT" << RESET << endl;
                cout << "" << endl;
                cout << C;
                cout << "" << endl;
                cout << "- MENU CLIENT -" << endl;
                cout << "01 - ACCES COMPTE" << endl; // ✅
                cout << "02 - MODIFIER CLIENT" << endl; // ✅
                cout << "03 - SUPPRIMER CLIENT" << endl; // ✅
                cout << "04 - ◀ RETOUR" << endl;

                if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4)){
                    cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                }

                cout << "" << endl;
                cout << "Votre choix : ";
                cin >> choix;
                
            } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4));

            switch (choix){
            case 1:
                MenuAccesCompte(B,C); // ✅
                break;
            
            case 2:
                MenuModifierClient(B,C); // ✅
                break;

            case 3:
                
                B.SupprimerClient(C.GetID()); // ✅
                MenuPrincipal(B);
                break;
            
            case 4:
                MenuRechercherClient(B);
                break;

            default:
                break;
            }
        }

            void MenuModifierClient(Banque &B, Client &C){ // ✅
                int choix = 0;
                
                do{
                    AfficherLogo();
                    cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ MODIFIER CLIENT" << RESET << endl;
                    cout << "" << endl;
                    cout << C;
                    cout << "" << endl;
                    cout << "- MENU COMPTE -" << endl;
                    cout << "01 - MODIFIER NOM" << endl; // ✅
                    cout << "02 - MODIFIER PRENOM" << endl; // ✅
                    cout << "03 - MODIFIER DATE DE NAISSANCE" << endl; // ✅
                    cout << "04 - ◀ RETOUR" << endl; // ✅

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4));

                switch (choix){
                case 1:
                    AfficherLogo();
                    C.SetNom();

                    MenuModifierClient(B,C);
                    break;
                
                case 2:
                    AfficherLogo();
                    C.SetPrenom();
                    MenuModifierClient(B,C);
                    break;

                case 3:
                    AfficherLogo();
                    C.SetDOB();
                    MenuModifierClient(B,C);
                    break;
                
                case 4:
                    MenuAfficherClient(B, C);
                    break;

                default:
                    break;
                }
            }

            void MenuAccesCompte(Banque &B, Client &C){ // ✅
                int choix = 0;
                
                do{
                    AfficherLogo();
                    cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE" << RESET << endl;
                    cout << "" << endl;
                    cout << C;
                    cout << "" << endl;
                    cout << "- MENU COMPTE -" << endl;
                    cout << "01 - AFFICHER COMPTE" << endl; // ✅
                    cout << "02 - OPERATION COMPTE" << endl; // ✅
                    cout << "03 - GESTION DES COMPTES" << endl; // ✅
                    cout << "04 - ◀ RETOUR" << endl; // ✅

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4));

                switch (choix){
                case 1:
                    MenuAfficherCompte(B,C); // ✅
                    break;
                
                case 2:
                    MenuOperationCompte(B,C); // ✅
                    break;

                case 3:
                    MenuGestionCompte(B,C); // ✅
                    break;
                
                case 4:
                    MenuAfficherClient(B, C); // ✅
                    break;

                default:
                    break;
                }
            }

                void MenuAfficherCompte(Banque &B, Client &C){ // ✅ Manque a styliser les affichages d'alex
                int choix = 0;
                string string;
                
                do{
                    AfficherLogo();
                    cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE ▶ AFFICHER COMPTE" << RESET << endl;
                    // cout << "" << endl;
                    // cout << C;
                    cout << "" << endl;
                    cout << "- MENU AFFICHAGE COMPTE -" << endl;
                    cout << "01 - AFFICHER TOUS LES COMPTES" << endl;
                    cout << "02 - AFFICHER COMPTE COURANT" << endl;
                    cout << "03 - AFFICHER LIVRET A" << endl;
                    cout << "04 - AFFICHER PEL" << endl;
                    cout << "05 - AFFICHER ASSURANCE VIE" << endl;
                    cout << "06 - ◀ RETOUR" << endl;

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5 || choix == 6)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5 || choix == 6));

                switch (choix){
                case 1:
                    AfficherLogo();
                    C.cCourant.AfficherCompte();
                    C.cLivretA.AfficherCompte();
                    C.cPel.AfficherCompte();
                    C.cAss.AfficherCompte();
                    cout << "" << endl;
                    cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
                    cin >> string;
                    choix = 0;
                    MenuAfficherCompte(B,C);
                    break;
                
                case 2:
                    AfficherLogo();
                    C.cCourant.AfficherCompte();
                    cout << "" << endl;
                    cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
                    cin >> string;
                    choix = 0;
                    MenuAfficherCompte(B,C);
                    break;

                case 3:
                    AfficherLogo();
                    C.cLivretA.AfficherCompte();
                    cout << "" << endl;
                    cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
                    cin >> string;
                    choix = 0;
                    MenuAfficherCompte(B,C);
                    break;
                
                case 4:
                    AfficherLogo();
                    C.cPel.AfficherCompte();
                    cout << "" << endl;
                    cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
                    cin >> string;
                    choix = 0;
                    MenuAfficherCompte(B,C);
                    break;
        
                case 5:
                    AfficherLogo();
                    C.cAss.AfficherCompte();
                    cout << "" << endl;
                    cout << "Appuyer sur une touche puis enter pour revenir au menu" << endl;
                    cin >> string;
                    choix = 0;
                    MenuAfficherCompte(B,C);
                    break;

                case 6:
                    MenuAccesCompte(B, C);
                    break;

                default:
                    break;
                }
            }

                void MenuOperationCompte(Banque &B, Client &C){ // ✅
                int choix = 0;
                double montant =0;
                
                do{
                    AfficherLogo();
                    cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE ▶ OPERATION COMPTE" << RESET << endl;
                    cout << "" << endl;
                    cout << C;
                    cout << "" << endl;
                    cout << "- MENU OPERATION COMPTE -" << endl;
                    cout << "01 - VIREMENT INTERNE" << endl; // ✅
                    cout << "02 - VIREMENT EXTERNE" << endl;
                    cout << "03 - RETIRER CASH" << endl; // ✅
                    cout << "04 - DEPOSER CASH" << endl; // ✅
                    cout << "05 - ◀ RETOUR" << endl;

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5));

                switch (choix){
                case 1: //Virement interne // ✅
                    AfficherLogo();
                    cout << "De combien voulez vous faire un virement ?" << endl;
                    cin >> montant;
                    C.virement_interne(montant);
                    MenuOperationCompte(B,C);
                    break;
                
                case 2: //Virement externe // ❌
                    AfficherLogo();
                    cout << "De combien voulez vous faire un virement ?" << endl;
                    cin >> montant;
                    B.VirementExterne(C,montant);
                    
                    MenuOperationCompte(B,C);
                    break;

                case 3: //Retirer Cash // ✅
                    AfficherLogo();
                    montant=0;
                    cout << "Combien voulez vous retirer sur votre compte courant ?" << endl;
                    cin >> montant;
                    C.DebiterCourant(montant);
                    MenuOperationCompte(B,C);
                    
                    break;
                
                case 4: //Deposer cash // ✅
                    AfficherLogo();
                    montant=0;
                    cout << "Combien voulez vous déposer sur votre compte courant ?" << endl;
                    cin >> montant;
                    C.CrediterCourant(montant);
                    MenuOperationCompte(B,C);
                    break;

                case 5: //Retour menu // ✅
                    MenuAccesCompte(B, C);
                    break;

                default:
                    break;
                }
            }

                void MenuGestionCompte(Banque &B, Client &C){ // ✅
                int choix = 0;
                
                do{
                    AfficherLogo();
                    cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE ▶ GESTION COMPTE" << RESET << endl;
                    cout << "" << endl;
                    cout << "- MENU OPERATION COMPTE -" << endl;
                    cout << "01 - OUVRIR UN NOUVEAU COMPTE" << endl;
                    cout << "02 - FERMER UN COMPTE" << endl;
                    cout << "03 - ◀ RETOUR" << endl;

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3));

                switch (choix){
                case 1: // Ouvrir un nouveau compte // ✅
                    AfficherLogo();
                    MenuOuvrirCompte(B,C);
                    //MenuGestionCompte();
                    break;
                
                case 2: // Fermer un compte // ✅
                    AfficherLogo();
                    MenuFermerCompte(B,C);
                    //MenuGestionCompte();
                    break;

                case 3:
                    MenuAccesCompte(B, C);
                    break;

                default:
                    break;
                }
            }

                    void MenuOuvrirCompte(Banque &B, Client &C){ // ✅
                        int choix = 0;
                    
                        do{
                            AfficherLogo();
                            cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE ▶ OUVRIR COMPTE" << RESET << endl;
                            cout << "" << endl;
                            cout << C;
                            cout << "" << endl;
                            cout << "- MENU OUVRIR COMPTE -" << endl;
                            cout << "01 - OUVRIR COMPTE COURANT" << endl; // ❌
                            cout << "02 - OUVRIR LIVRET A" << endl;// ❌
                            cout << "03 - OUVRIR PEL" << endl; // ❌
                            cout << "04 - OUVRIR ASSURANCE VIE" << endl; // ❌
                            cout << "05 - ◀ RETOUR" << endl;

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5));

                switch (choix){
                case 1: //01 - OUVRIR COMPTE COURANT ❌
                    AfficherLogo();
                    C.OuvrirCourant();
                    MenuOuvrirCompte(B, C);
                    break;
                
                case 2: //02 - OURIR LIVRET A // ❌
                    AfficherLogo();
                    C.OuvrirLivretA();
                    MenuOuvrirCompte(B, C);
                    break;

                case 3: //03 - OUVRIR PEL ❌
                    AfficherLogo();
                    C.OuvrirPEL();
                    MenuOuvrirCompte(B, C);
                    break;
                
                case 4: // OUVRIR ASSURANCE VIE ❌
                    AfficherLogo();
                    C.OuvrirAss();
                    MenuOuvrirCompte(B, C);
                    break;

                case 5: //Retour menu // ✅
                    MenuAccesCompte(B, C);
                    break;

                default:
                    break;
                }
            }

                    void MenuFermerCompte(Banque &B, Client &C){ // ✅
                        int choix = 0;
                    
                        do{
                            AfficherLogo();
                            cout << GREY << " ▶ MENU PRINCIPAL ▶ RECHERCHER CLIENT ▶ CLIENT ▶ ACCES COMPTE ▶ FERMER COMPTE" << RESET << endl;
                            cout << "" << endl;
                            cout << C;
                            cout << "" << endl;
                            cout << "- MENU OUVRIR COMPTE -" << endl;
                            cout << "01 - FERMER COMPTE COURANT" << endl; // ✅
                            cout << "02 - FERMER LIVRET A" << endl;// ✅
                            cout << "03 - FERMER PEL" << endl; // ✅
                            cout << "04 - FERMER ASSURANCE VIE" << endl; // ✅
                            cout << "05 - ◀ RETOUR" << endl;

                    if (!(choix == 0 ||choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5)){
                        cout << REDBLINK << "ERREUR : Veuillez choisir une des propositions" << RESET << endl;
                    }

                    cout << "" << endl;
                    cout << "Votre choix : ";
                    cin >> choix;
                    
                } while (!(choix == 1 || choix == 2 || choix == 3 || choix == 4 || choix == 5));

                switch (choix){
                case 1: //01 - OUVRIR COMPTE COURANT ✅
                    AfficherLogo();
                    C.FermerCourant();
                    MenuOuvrirCompte(B, C);
                    break;
                
                case 2: //02 - OURIR LIVRET A // ✅
                    AfficherLogo();
                    C.FermerLivretA();
                    MenuOuvrirCompte(B, C);
                    break;

                case 3: //03 - OUVRIR PEL ✅
                    AfficherLogo();
                    C.FermerPEL();
                    MenuOuvrirCompte(B, C);
                    break;
                
                case 4: // OUVRIR ASSURANCE VIE ✅
                    AfficherLogo();
                    C.FermerAss();
                    MenuOuvrirCompte(B, C);
                    break;

                case 5: //Retour menu // ✅
                    MenuAccesCompte(B, C);
                    break;

                default:
                    break;
                }
            }


