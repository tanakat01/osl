#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/ntesukiSimulationSearcherProof.tcc"
#include "osl/ntesuki/ntesukiSimulationSearcherDisproof.tcc"
#include "osl/ntesuki/dfpnNtesuki.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class NtesukiSimulationSearcherTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(NtesukiSimulationSearcherTest);
  CPPUNIT_TEST(test0Tesuki0);
  CPPUNIT_TEST(test0Tesuki1);
  CPPUNIT_TEST(test0Tesuki2);
  CPPUNIT_TEST(test1Tesuki0);
  CPPUNIT_TEST(test1Tesuki0Fail);
  CPPUNIT_TEST_SUITE_END();
public:
  void test0Tesuki0();
  void test0Tesuki1();
  void test0Tesuki2();
  void test1Tesuki0();
  void test1Tesuki0Fail();
};


using namespace osl;
using namespace osl::ntesuki;
extern bool isShortTest;

typedef  GetAttackMoves attack_t;
typedef  GetRichDefenseMoves defense_t;

static void compare_simulation(SimpleState& sstate_orig,
			       SimpleState& sstate,
			       const int ntesuki_correct,
			       const bool correct)
{
  PathEncoding path;
  HashEffectState state_orig(sstate_orig);
  NtesukiCheckmateReason ntesukiCheckmateReason;
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t>
    searcher(state_orig, 100000, !isShortTest);
  
  const int ntesuki_num = searcher.searchSlow(state_orig.getTurn());
  CPPUNIT_ASSERT(ntesuki_correct == ntesuki_num);
  
  HashEffectState state(sstate);

  NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
    simulator(state, searcher.getTable(), path,
	      searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
  bool result = simulator.startFromAttackProof<BLACK>(state.getHash(),
						      state_orig.getHash(),
						       ntesuki_num,
						       0);
  CPPUNIT_ASSERT(correct == result);
}

void NtesukiSimulationSearcherTest::
test0Tesuki0()
{
  SimpleState sstate_orig = CsaString(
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
  SimpleState sstate = CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3+FU+FU *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  compare_simulation(sstate_orig, sstate, 0, true);
}

void NtesukiSimulationSearcherTest::
test0Tesuki1()
{
  SimpleState sstate_orig = CsaString(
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
  SimpleState sstate = CsaString(
    "P1 *  *  *  *  *  * -KI-OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3+FU+FU *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  compare_simulation(sstate_orig, sstate, 0, false);
}

void NtesukiSimulationSearcherTest::
test0Tesuki2()
{
  SimpleState sstate_orig = CsaString(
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
  SimpleState sstate = CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3+FU+FU *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "+\n").getInitialState();
  compare_simulation(sstate_orig, sstate, 0, false);
}

void NtesukiSimulationSearcherTest::
test1Tesuki0()
{
  if (isShortTest) return;
  PathEncoding path;
  SimpleState sstate_orig = CsaString(
				      "P1-KY *  * -KI *  *  *  * -KY\n"
				      "P2-OU * -GI *  *  *  *  *  * \n"
				      "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				      "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				      "P5+FU * -FU * -KI * +GI-KE * \n"
				      "P6 *  *  *  *  *  *  *  * +FU\n"
				      "P7 * -NG * +FU * -TO-UM *  * \n"
				      "P8 *  *  * +KI+KI *  * -RY * \n"
				      "P9+KY+KE+OU * +FU *  *  * +KY\n"
				      "P+00KA\n"
				      "P-00FU00FU00FU00FU00FU\n"
				      "+\n").getInitialState();
  HashEffectState state_orig(sstate_orig);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t>
    searcher(state_orig, 100000, !isShortTest);
  const int ntesuki_num = searcher.searchSlow(state_orig.getTurn());
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);
    
    
  {
    SimpleState sstate = CsaString(
				   "P1-KY *  * -KI *  *  *  * -KY\n"
				   "P2-OU * -GI *  *  *  *  *  * \n"
				   "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				   "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				   "P5+FU * -FU * -KI * +GI-KE * \n"
				   "P6 *  *  *  *  *  *  *  * +FU\n"
				   "P7 * -NG * +FU * -TO-UM *  * \n"
				   "P8 *  *  * +KI+KI *  * -RY * \n"
				   "P9+KY+KE+OU * +FU *  *  * +KY\n"
				   "P+00KA\n"
				   "P-00FU00FU00FU00FU00FU\n"
				   "+\n").getInitialState();
    HashEffectState state(sstate);

    NtesukiCheckmateReason ntesukiCheckmateReason;
    NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
      simulator(state, searcher.getTable(), path,
		searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
    bool result = simulator.startFromAttackProof<BLACK>(state.getHash(),
							state_orig.getHash(),
							ntesuki_num,
							0);
    CPPUNIT_ASSERT(result);
    result = simulator.startFromAttackProof<BLACK>(state_orig.getHash(),
						   state.getHash(),
						   ntesuki_num,
						   0);
    CPPUNIT_ASSERT(result);
  }

  {
    SimpleState sstate = CsaString(
				   "P1-KY *  * -KI *  *  *  * -KY\n"
				   "P2-OU * -GI *  *  *  *  *  * \n"
				   "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				   "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				   "P5+FU * -FU * -KI * +GI-KE * \n"
				   "P6 *  *  *  *  *  *  *  * +FU\n"
				   "P7 * -NG * +FU * -TO-UM *  * \n"
				   "P8 *  *  * +KI+KI *  * -RY * \n"
				   "P9+KY+KE+OU * +FU *  *  * +KY\n"
				   "P-00FU00FU00FU00FU00FU00KA\n"
				   "+\n").getInitialState();
    HashEffectState state(sstate);

    NtesukiCheckmateReason ntesukiCheckmateReason;
    NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
      simulator(state, searcher.getTable(), path,
		searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
    bool result = simulator.startFromAttackProof<BLACK>(state.getHash(),
							state_orig.getHash(),
							ntesuki_num,
							0);
    CPPUNIT_ASSERT(!result);
  }

  {
    SimpleState sstate = CsaString(
				   "P1-KY *  * -KI *  *  *  *  * \n"
				   "P2-OU * -GI *  *  *  *  * -KY\n"
				   "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				   "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				   "P5+FU * -FU * -KI * +GI-KE * \n"
				   "P6 *  *  *  *  *  *  *  * +FU\n"
				   "P7 * -NG * +FU * -TO-UM *  * \n"
				   "P8 *  *  * +KI+KI *  * -RY * \n"
				   "P9+KY+KE+OU * +FU *  *  * +KY\n"
				   "P+00KA\n"
				   "P-00FU00FU00FU00FU00FU\n"
				   "+\n").getInitialState();
    HashEffectState state(sstate);

    NtesukiCheckmateReason ntesukiCheckmateReason;
    NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
      simulator(state, searcher.getTable(), path,
		searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
    bool result = simulator.startFromAttackProof<BLACK>(state.getHash(),
							state_orig.getHash(),
							ntesuki_num,
							0);
    CPPUNIT_ASSERT(result);
  }
}

void NtesukiSimulationSearcherTest::
test1Tesuki0Fail()
{
  if (isShortTest) return;
  SimpleState sstate_orig = CsaString(
				      "P1-KY *  * -KI *  *  *  * -KY\n"
				      "P2-OU * -GI *  *  *  *  *  * \n"
				      "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				      "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				      "P5+FU * -FU * -KI * +GI-KE * \n"
				      "P6 *  *  *  *  *  *  *  * +FU\n"
				      "P7 * -NG * +FU * -TO-UM *  * \n"
				      "P8 *  *  * +KI+KI *  * -RY * \n"
				      "P9+KY+KE+OU * +FU *  *  * +KY\n"
				      "P-00FU00FU00FU00FU00FU00KA\n"
				      "+\n").getInitialState();
  HashEffectState state_orig(sstate_orig);
  DfpnNtesukiSearcher<HashEffectState, attack_t, defense_t>
    searcher(state_orig, 100000, !isShortTest, 2);
  const int ntesuki_num = searcher.searchSlow(state_orig.getTurn());
  CPPUNIT_ASSERT_EQUAL(-1, ntesuki_num);
    
  PathEncoding path(state_orig.getTurn());
    
  {
    SimpleState sstate = CsaString(
				   "P1-KY *  * -KI *  *  *  * -KY\n"
				   "P2-OU * -GI *  *  *  *  *  * \n"
				   "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				   "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				   "P5+FU * -FU * -KI * +GI-KE * \n"
				   "P6 *  *  *  *  *  *  *  * +FU\n"
				   "P7 * -NG * +FU * -TO-UM *  * \n"
				   "P8 *  *  * +KI+KI *  * -RY * \n"
				   "P9+KY+KE+OU * +FU *  *  * +KY\n"
				   "P-00FU00FU00FU00FU00FU00KA\n"
				   "+\n").getInitialState();
    HashEffectState state(sstate);

    NtesukiCheckmateReason ntesukiCheckmateReason;
    NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
      simulator(state, searcher.getTable(), path,
		searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
    bool result = simulator.startFromAttackDisproof<BLACK>(state.getHash(),
						   state_orig.getHash(),
						   1,
						   0);
    CPPUNIT_ASSERT(result);
  }

  {
    SimpleState sstate = CsaString(
				   "P1-KY *  * -KI *  *  *  * -KY\n"
				   "P2-OU * -GI *  *  *  *  *  * \n"
				   "P3-FU-FU-KE-FU+RY *  *  *  * \n"
				   "P4 *  * +KE * -FU+FU+GI-FU-FU\n"
				   "P5+FU * -FU * -KI * +GI-KE * \n"
				   "P6 *  *  *  *  *  *  *  * +FU\n"
				   "P7 * -NG * +FU * -TO-UM *  * \n"
				   "P8 *  *  * +KI+KI *  * -RY * \n"
				   "P9+KY+KE+OU * +FU *  *  * +KY\n"
				   "P+00KA\n"
				   "P-00FU00FU00FU00FU00FU\n"
				   "+\n").getInitialState();
    HashEffectState state(sstate);

    NtesukiCheckmateReason ntesukiCheckmateReason;
    NtesukiSimulationSearcher<HashEffectState, attack_t, defense_t>
      simulator(state, searcher.getTable(), path,
		searcher.getCheckmater(), ntesukiCheckmateReason, !isShortTest);
  
    bool result = simulator.startFromAttackDisproof<BLACK>(state.getHash(),
						   state_orig.getHash(),
						   1,
						   0);
    CPPUNIT_ASSERT(!result);
  }
}
CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiSimulationSearcherTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
