/* problems.cc
 */
#include "problems.h"
#include <sstream>
#include <iostream>

const osl::Problem osl::problems1[] = {
  {
    "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
    "P2 * -HI *  *  *  * -KI-KA * \n"
    "P3-FU * -FU-FU-FU-FU-FU * -FU\n"
    "P4 * -FU *  *  *  *  * -FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU+FU+FU+FU * +FU\n"
    "P8 * +KA *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "P-00FU\n"
    "+\n",
    { "+2824HI", }
  },
  {
    "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
    "P2 * -HI *  *  *  * -KI-KA * \n"
    "P3-FU * -FU-FU-FU-FU-FU * -FU\n"
    "P4 * -FU *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU+FU+FU+FU * +FU\n"
    "P8 * +KA *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "P+00FU\n"
    "+\n",
    { "+2423TO", }
  },
  {
    "P1-KY-KE-GI-KI-OU * -GI-KE-KY\n"
    "P2 * -HI *  *  *  * -KI-KA * \n"
    "P3-FU * -FU-FU-FU-FU-FU-FU-FU\n"
    "P4 * -FU *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU+FU+FU+FU * +FU\n"
    "P8 * +KA *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "-\n",
    { "-2324FU", }
  },
  {
    "P1-KY-KE-GI-KI-OU-KI * -KE-KY\n"
    "P2 *  *  *  *  *  *  * -GI * \n"
    "P3-FU *  * -FU-FU-FU * -FU-FU\n"
    "P4 *  * -FU *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 * -HI *  *  *  *  *  *  * \n"
    "P7+FU *  * +FU+FU+FU+FU+FU+FU\n"
    "P8 *  * +HI *  * +OU *  *  * \n"
    "P9+KY+KE+GI+KI * +KI+GI+KE+KY\n"
    "P+00KA00FU\n"
    "P-00KA00FU00FU\n"
    "+\n",
    { "+0095KA", }
  },
};
const int osl::numProblems1 = sizeof(osl::problems1)/sizeof(osl::Problem);

//	"P1 *  *  *  *  *  *  *  *  * \n"
//	"P2 *  *  *  *  *  *  *  *  * \n"
//	"P3 *  *  *  *  *  *  *  *  * \n"
//	"P4 *  *  *  *  *  *  *  *  * \n"
//	"P5 *  *  *  *  *  *  *  *  * \n"
//	"P6 *  *  *  *  *  *  *  *  * \n"
//	"P7 *  *  *  *  *  *  *  *  * \n"
//	"P8 *  *  *  *  *  *  *  *  * \n"
//	"P9 *  *  *  *  *  *  *  *  * \n"
//	"P+\n"
//	"P-\n"
//	"+\n",

bool osl::Problem::acceptable(Move m) const
{
  std::stringstream ss;
  csaShow(ss, m);
  for (int i=0; i<MaxExpected; ++i)
  {
    if (! expected[i])
      return false;
    if (ss.str() == expected[i])
      return true;
    std::cerr << ss.str() << " != " << expected[i] << "\n";
  }
  return false;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
