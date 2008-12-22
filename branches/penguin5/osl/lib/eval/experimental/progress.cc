#include "osl/eval/experimental/progress.h"

osl::misc::CArray<int, 256> osl::eval::experimental::ProgressBonus::table;

int osl::eval::experimental::ProgressBonus::eval(Progress16 black,
						 Progress16 white)
{
  return table[index(black, white)];
}

void osl::eval::experimental::ProgressBonus::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }

  for (int black = 0; black < 16; ++black)
  {
    for (int white = 0; white < 16; ++white)
    {
      if (black <= white)
      {
	table[index(Progress16(black), Progress16(white))] =
	  -table[index(Progress16(white), Progress16(black))];
      }
    }
  }
}
