#include "osl/record/csaString.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/perfmon.h"
#include <time.h>
#include <sys/time.h>
#include <iostream>
using namespace osl;
using namespace osl::checkmate;

int main()
{
  SimpleState state=CsaString(
"P1-KY *  *  * -KY * -FU-KE * \n"
"P2 *  *  *  * -OU *  *  *  * \n"
"P3 *  *  * -FU-FU+RY *  * -KY\n"
"P4-FU *  * -GI *  *  *  *  * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6+FU *  * +RY *  * +FU *  * \n"
"P7 * +FU * +FU+FU+FU *  *  * \n"
"P8 *  * +OU * -TO *  *  *  * \n"
"P9+KY *  *  *  *  *  * +KE * \n"
"P+00KI00GI00GI00GI00KE00KE00FU00FU00FU00KI\n"
"P-00KA00KA00KI00FU00FU00FU00FU00KI\n"
"-\n").getInitialState();
  Move lastMove=newMove(newPosition(4,4),newPosition(4,3),PROOK,
			PTYPE_EMPTY,false,BLACK);
  ProofDisProof pdp;
  FixedDepthSearcher searcher(state);
  for(int i=0;i<=4;i++)
  {
    searcher.setCount(0);
    std::cerr << "level " << i << std::endl;
    clock_start();
    pdp=searcher.hasEscapeMove<BLACK>(lastMove,i);
    clock_stop("total", searcher.getCount());
    std::cerr << pdp << std::endl;
#if 0
    clock_start();
    pdp=searcher.hasEscapeMove<BLACK>(astMove,i);
    clock_stop("total", searcher.getCount());
#endif
  }
  return 0;
}
