//Tristan 🔥

#include "banque.h"

void AfficherLogo();

void MenuPrincipal(Banque &B);

    void MenuGererBanque(Banque &B);
    void MenuRechercherClient(Banque &B);

        void MenuAfficherClient(Banque &B, Client &C);
            
            void MenuModifierClient(Banque &B, Client &C);
            void MenuAccesCompte(Banque &B, Client &C);

                void MenuAfficherCompte(Banque &B, Client &C);
                void MenuOperationCompte(Banque &B, Client &C);
                void MenuGestionCompte(Banque &B, Client &C);

                    void MenuOuvrirCompte(Banque &B, Client&C);
                    void MenuFermerCompte(Banque &B, Client&C);

