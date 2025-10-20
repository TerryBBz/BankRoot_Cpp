#include "compte.h"

#ifndef ASS_H
#define ASS_H

class ASS : public Compte
{
private:
  bool retraitAutorise;

public:
  ASS(double solde = 0, string iban = "FR76", double decouvertAutorise = 0, double tauxInterets = 3.6, int anneeOuverture = 2025, double plafond = 22950, bool retraitAutorise = false);

  ~ASS();

  ASS &operator=(const ASS &affecte);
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
  void AutoriserRetrait();
  bool GetRetraitAutorise();

  // Conversion
  string ToString();
};

#endif
