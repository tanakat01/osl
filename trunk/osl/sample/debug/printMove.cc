/* printMove.cc
 */
#include "osl/move.h"
#include <iostream>

using namespace osl;
int main()
{
    int move;
    while (std::cin >> move)
    {
	Move m = static_cast<Move>(move);
	std::cout << m << std::endl;
    }
}


/* ------------------------------------------------------------------------- */
