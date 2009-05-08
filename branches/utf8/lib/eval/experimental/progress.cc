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


osl::misc::CArray<int, 256> osl::eval::experimental::ProgressAttackDefense::table;

int osl::eval::experimental::ProgressAttackDefense::eval(
  Progress16 black_attack, Progress16 white_defense,
  Progress16 white_attack, Progress16 black_defense)
{
  return table[index(black_attack, white_defense)] -
    table[index(white_attack, black_defense)];
}

void osl::eval::experimental::
ProgressAttackDefense::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}


osl::misc::CArray<int, 65536>
osl::eval::experimental::ProgressAttackDefenseAll::table;

int osl::eval::experimental::ProgressAttackDefenseAll::eval(
  Progress16 black_attack, Progress16 white_defense,
  Progress16 white_attack, Progress16 black_defense)
{
  return table[index(black_attack, white_defense,
		     white_attack, black_defense)];
}

void osl::eval::experimental::
ProgressAttackDefenseAll::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
  for (int ba = 0; ba < 16; ++ba)
  {
    for (int wd = 0; wd < 16; ++wd)
    {
      for (int wa = 0; wa < 16; ++wa)
      {
	for (int bd = 0; bd < 16; ++bd)
	{
	  if (ba + wd < wa + bd)
	  {
	    table[index(Progress16(ba), Progress16(wd),
			Progress16(wa), Progress16(bd))] =
	      -table[index(Progress16(wa), Progress16(bd),
			   Progress16(ba), Progress16(wd))];
	  }
	}
      }
    }
  }
}
