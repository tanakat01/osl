/* printMove.cc
 */
#include "osl/move.h"
#include "osl/record/csa.h"
#include <iostream>

bool csa_mode = true;
using namespace osl;
int main()
{
    int move;
    while (std::cin >> move)
    {
	Move m = Move::makeDirect(move);
	if (csa_mode)
	    std::cout << record::csa::show(m) << std::endl;
	else
	    std::cout << m << std::endl;
    }
}


/* ------------------------------------------------------------------------- */
