#include "date.h"

bool Date::operator==(const Date &D1) const
{
  if (D1.jour == jour && D1.mois == mois && D1.an == an)
  {
    return true;
  }
  return false;
}

Date::Date(int day, int month, int year)
{
  jour = day;
  mois = month;
  an = year;
}
Date::Date(const Date &copie)
{
  jour = copie.jour;
  mois = copie.mois;
  an = copie.an;
}
Date::~Date()
{
}

// Opérateurs
Date &Date::operator=(const Date &date)
{
  this->jour = date.jour;
  this->mois = date.mois;
  this->an = date.an;
  return (*this);
}

ostream &operator<<(ostream &out, const Date &date)
{
  string slash = "/";
  out << date.jour << slash << date.mois << slash << date.an << endl;
  return out;
}

istream &operator>>(istream &in, Date &date)
{
  do
  {
    cout << "Saisir date (Format: JJ MM AAAA)" << endl;
    in >> date.jour >> date.mois >> date.an;

  } while (!date.IsValide());
  return in;
}

// Getters et Setters
void Date::SetDate()
{
  do
  {
    cout << "Saisir date (Format: JJ MM AAAA)" << endl;
    cin >> this->jour >> this->mois >> this->an;

  } while (!this->IsValide());
}
string Date::GetDate() const
{
  return to_string(jour) + "/" + to_string(mois) + "/" + to_string(an);
}

// Fonctions
//  Vérifie qu'une date est valide
bool Date::IsValide() const
{
  const int tabMois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (mois < 1 || mois > 12)
  {
    cerr << RED << "Date invalide" << RESET << endl;
    return false;
  }

  if (jour < 1)
  {
    cerr << RED << "Date invalide" << RESET << endl;
    return false;
  }

  if ((IsBissextile(an) && mois == 2 && jour > tabMois[mois - 1] + 1) || (!IsBissextile(an) && jour > tabMois[mois - 1]))
  {
    cerr << RED << "Date invalide: jour trop grand pour ce mois" << RESET << endl;
    return false;
  }

  // cout << GREEN << "Date valide" << RESET<< endl;
  return true;
}
// Retourne true si un date est bisextile
bool Date::IsBissextile(int an) const
{
  if ((an % 4 == 0 && an % 100 != 0) || an % 400 == 0)
  {
    // cout << "Est bissextile" << endl;
    return true;
  }
  // cout << "N'est pas bissextile" << endl;
  return false;
}

// Gestion base de données
string Date::ToString()
{
  return to_string(this->jour) + "/" + to_string(this->mois) + "/" + to_string(this->an);
}

