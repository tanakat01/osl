/* printPiece.cc
 */
#include "osl/piece.h"
#include <iostream>

using namespace osl;
int main()
{
    unsigned long long piece;
    while (std::cin >> piece)
    {
	Piece p = static_cast<Piece>(piece);
	std::cout << p << std::endl;
    }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
