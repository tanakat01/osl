/* dfpnntesuki.cc
 */
#include "osl/ntesuki/dfpnNtesuki.h"
#include "osl/state/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_generator/escape.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/ntesuki/dumpPdNtesukiTable.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

class dfpnNtesukiTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(dfpnNtesukiTest);
  CPPUNIT_TEST(test0tesuki0);
  CPPUNIT_TEST(test1tesuki0);
  CPPUNIT_TEST(test2tesuki0);
  CPPUNIT_TEST(test3tesuki0);
  CPPUNIT_TEST(test0tesuki1);
  CPPUNIT_TEST(test1tesuki1);
  CPPUNIT_TEST(test2tesuki1);
  CPPUNIT_TEST(test3tesuki1);
  //CPPUNIT_TEST(test2tesukiWithEscape);

  CPPUNIT_TEST_SUITE_END();
public:
  void test0tesuki0();
  void test0tesuki1();
  void test1tesuki0();
  void test1tesuki1();
  void test2tesuki0();
  void test2tesuki1();
  void test3tesuki0();
  void test3tesuki1();
  //void test2tesukiWithEscape();
};
CPPUNIT_TEST_SUITE_REGISTRATION(dfpnNtesukiTest);

using namespace osl;
using namespace osl::ntesuki;
extern bool isShortTest;
const size_t limit = 40000;

typedef  GetMultipleAttackMoves attack_t;
typedef  GetNoMoves defense_t;

void dfpnNtesukiTest::test0tesuki0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(0, ntesuki_num);
}

void dfpnNtesukiTest::test0tesuki1()
{
  SimpleState state=CsaString(
    "P1-KY-KE-GI-KI-OU-KI+UM-KE-KY\n"
    "P2 * -HI *  * +KA *  *  *  * \n"
    "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
    "P4 *  *  *  *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 *  *  *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "P+00GI\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(0, ntesuki_num);
}

void dfpnNtesukiTest::test1tesuki0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);
}

void dfpnNtesukiTest::test1tesuki1()
{
  SimpleState state=CsaString(
    "P1-KY-KE-GI-KI-OU-KI+UM-KE-KY\n"
    "P2 * -HI *  *  *  *  *  *  * \n"
    "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
    "P4 *  *  *  *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 *  *  *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "P+00GI00KA\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);
}

void dfpnNtesukiTest::test2tesuki0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  * +FU * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(2, ntesuki_num);
}

void dfpnNtesukiTest::test2tesuki1()
{
  SimpleState state=CsaString(
    "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
    "P2 * -HI *  *  *  *  * +UM * \n"
    "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
    "P4 *  *  *  *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  * +FU *  *  *  *  *  * \n"
    "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
    "P8 *  *  *  *  *  *  * +HI * \n"
    "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
    "P+00KA\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(2, ntesuki_num);
}

void dfpnNtesukiTest::test3tesuki0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest, 4);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());
  CPPUNIT_ASSERT_EQUAL(3, ntesuki_num);
}

void dfpnNtesukiTest::test3tesuki1()
{
  SimpleState state=CsaString(
			      "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			      "P2 * -HI *  *  *  *  * -KA * \n"
			      "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
			      "P4 *  *  *  *  *  * -FU *  * \n"
			      "P5 *  *  *  *  *  *  *  *  * \n"
			      "P6 *  * +FU *  *  *  *  *  * \n"
			      "P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
			      "P8 * +KA *  *  *  *  * +HI * \n"
			      "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			      "+\n").getInitialState();
  HashEffectState hState(state);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t> searcher (hState, limit, !isShortTest, 4);

  const int ntesuki_num = searcher.searchSlow(hState.getTurn());

#if 0
  const PdNtesukiTable& table = searcher.getTable();
  {
    SimpleState state=CsaString(
				"P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
				"P2 * -HI *  *  *  *  * -KA * \n"
				"P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
				"P4 *  *  *  *  *  * -FU *  * \n"
				"P5 *  *  *  *  *  *  *  *  * \n"
				"P6 *  * +FU *  *  *  *  *  * \n"
				"P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
				"P8 * +KA *  *  *  *  * +HI * \n"
				"P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
				"+\n").getInitialState();
    HashEffectState hState(state);

    std::cerr << "\n" << hState;
    {//DEBUG
      HashKey key = hState.getHash()
	.newHashWithMove(Move(Position(9, 7), Position(9,6), PAWN,
			      PTYPE_EMPTY, false, BLACK))
	.newHashWithMove(Move::PASS())
	.newHashWithMove(Move(Position(7, 6), Position(7,5), PAWN,
			      PTYPE_EMPTY, false, BLACK))
	//.newHashWithMove(Move::PASS())
	;
      const PdNtesukiRecord* record =
	//table.find(key, Position::STAND());
	table.find(key, Position(7, 5));
      for (int j = 3; j >= 0; --j)
	std::cerr << "\t" << (*record)[j] << "\n";

      const MoveVector& moves = record->moves_ntesuki;
      for (size_t i = 0; i < moves.size(); ++i)
      {
	const PdNtesukiRecord *child_record =
	  table.find(key.newHashWithMove(moves[i]), moves[i].to());
	if (child_record)
	{
	  std::cerr << moves[i];
	  std::cerr << "\n";
	  for (int j = 3; j >= 0; --j)
	    std::cerr << "\t" << (*child_record)[j];
	  std::cerr << "\n";
	}
	else
	{
	  std::cerr << moves[i] << "\tnot generated\n";
	}
	  
      }
    }//DEBUG
    const PdNtesukiTable::RecordList *rl= table.findState(hState.getHash());
    for(PdNtesukiTable::RecordList::const_iterator rit = rl->begin();
	rit != rl->end();
	++rit)
    {
      std::cerr << "\n" << rit->first
		<< "\t" << rit->second[3].proof()
		<< "\t" << rit->second[3].disproof();
      std::cerr << "\n" << rit->first
		<< "\t" << rit->second[2].proof()
		<< "\t" << rit->second[2].disproof();
      std::cerr << "\n" << rit->first
		<< "\t" << rit->second[1].proof()
		<< "\t" << rit->second[1].disproof();
      std::cerr << "\n" << rit->first
		<< "\t" << rit->second[0].proof()
		<< "\t" << rit->second[0].disproof();
    }
  }
  {
    std::ofstream os("dump.dot");
    DumpPdNtesukiTable dumper(os, table, true, 0);
    dumper.dump(3, 3, hState.getHash());
  }
  {
    for(PdNtesukiTable::Table::const_iterator pit = table.begin();
	pit != table.end();
	++pit)
    {
#define rl (pit->second)
      if (rl.size() > 1)
      {
	std::cerr << pit->first << rl.size();
	for(PdNtesukiTable::RecordList::const_iterator rit = rl.begin();
	    rit != rl.end();
	    ++rit)
	{
	  std::cerr << "\n" << rit->first;
	}
      }
#undef rl
    }
  }
#endif  
  CPPUNIT_ASSERT_EQUAL(3, ntesuki_num);

}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
