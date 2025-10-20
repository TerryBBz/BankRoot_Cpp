#include "banque.h"
#include "menu.h"
#include <iostream>

int main()
{
  Banque banque;
  banque.LoadBanque();
  MenuPrincipal(banque);

}
