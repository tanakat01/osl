#include "osl/liberty8.h"
#include "osl/simpleState.h"
#include "osl/numEffectState.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class liberty8Test : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( liberty8Test );
  CPPUNIT_TEST( testShortMaskTable );
  CPPUNIT_TEST( testLongEffectTable );
  CPPUNIT_TEST( testBasic );
  CPPUNIT_TEST( testCsaFiles );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testShortMaskTable();
  void testLongEffectTable();
  void testBasic();
  void testCsaFiles();
};

using namespace osl;
using namespace osl::record;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(liberty8Test);

void liberty8Test::testShortMaskTable(){
  {
    NearMask nearMask=
      liberty8Table.getShortMask<BLACK>(PAWN,newPosition(5,7),
					newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(0xff & ~(DirectionTraits<D>::mask),nearMask);
  }
  {
    NearMask nearMask=
      liberty8Table.getShortMask<BLACK>(GOLD,newPosition(5,7),
					newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(0xff & ~(DirectionTraits<D>::mask|
				  DirectionTraits<DL>::mask|
				  DirectionTraits<DR>::mask),
			 nearMask);

  }
  {
    NearMask nearMask=
      liberty8Table.getShortMask<WHITE>(PROOK,newPosition(4,3),
					newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(0xff & ~(DirectionTraits<D>::mask),nearMask);
    // DLは伸ばせるので除外する
  }
}

void liberty8Test::testLongEffectTable(){
  {
    LongEffect8 longEffect=
      liberty8Table.getLongEffect<BLACK>(ROOK,newPosition(4,8),
					 newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(newOffset(-1,1),
			 longEffect.getOffset());
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<DR>::mask,
			 longEffect.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<R>::mask,
			 longEffect.getMask(1));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<UR>::mask,
			 longEffect.getMask(2));
  }
  {
    LongEffect8 longEffect=
      liberty8Table.getLongEffect<WHITE>(PBISHOP,newPosition(1,1),
					 newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(newOffset(1,1),
			 longEffect.getOffset());
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<DL>::mask,
			 longEffect.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<UR>::mask,
			 longEffect.getMask(1));
    CPPUNIT_ASSERT_EQUAL(0u,
			 longEffect.getMask(2));
  }
  {
    LongEffect8 longEffect=
      liberty8Table.getLongEffect<WHITE>(LANCE,newPosition(1,6),
					 newPosition(1,8));
    //    std::cout << longEffect << std::endl;
    // Dはdirect
    CPPUNIT_ASSERT_EQUAL(newOffset(0,1),
			 longEffect.getOffset());
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<D>::mask,
			 longEffect.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<U>::mask,
			 longEffect.getMask(1));
    CPPUNIT_ASSERT_EQUAL(0u,
			 longEffect.getMask(2));
  }
  {
    LongEffect8 longEffect=
      liberty8Table.getLongEffect<BLACK>(PROOK,newPosition(3,1),
					 newPosition(6,2));
    //    std::cout << longEffect << std::endl;
    // Dはdirect
    CPPUNIT_ASSERT_EQUAL(newOffset(-1,-1),
			 longEffect.getOffset());
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<UR>::mask,
			 longEffect.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<U>::mask,
			 longEffect.getMask(1));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<UL>::mask,
			 longEffect.getMask(2));
  }
  {
    LongEffect8 longEffect=
      liberty8Table.getLongEffect<BLACK>(ROOK,newPosition(4,4),
					 newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(newOffset(-1,0),
			 longEffect.getOffset());
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<R>::mask,
			 longEffect.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<DR>::mask,
			 longEffect.getMask(1));
    CPPUNIT_ASSERT_EQUAL(0u,
			 longEffect.getMask(2));
    LongEffect8 longEffect2=
      liberty8Table.getLongEffect2<BLACK>(newPosition(4,4),
					  newPosition(5,5));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<U>::mask,
			 longEffect2.getMask(0));
    CPPUNIT_ASSERT_EQUAL(0xff & DirectionTraits<UL>::mask,
			 longEffect2.getMask(1));
  }
}

void liberty8Test::testBasic(){
  {
    SimpleState state=CsaString(
"P1-KY-KE *  *  *  *  *  *  * \n"
"P2 *  *  *  *  *  * -KI-OU * \n"
"P3 *  * -FU *  * -KI *  *  * \n"
"P4-FU-HI *  *  *  *  * +GI-KY\n"
"P5 * -FU+FU * -FU-FU-FU-FU+FU\n"
"P6+FU *  *  *  *  * +KE * -KY\n"
"P7 * +FU * +FU * +FU+FU+FU * \n"
"P8+KY *  *  *  * +KI+KI * +OU\n"
"P9 * +KE-UM * +KA *  * +KE * \n"
"P-00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00GI\n"
"P-00GI\n"
"P-00GI\n"
"P-00HI\n"
"+\n"
).getInitialState();
    Liberty8<WHITE> liberty8White(state,state.getKingPosition<WHITE>());
    CPPUNIT_ASSERT(liberty8White.getMask()==
		   (DirectionTraits<UR>::mask|
		    DirectionTraits<U>::mask|
		    DirectionTraits<UL>::mask|
		    DirectionTraits<R>::mask)
		   ||
		   (std::cout << liberty8White << std::endl,0)
		   );
    Liberty8<BLACK> liberty8Black(state,state.getKingPosition<BLACK>());
    CPPUNIT_ASSERT(liberty8Black.getMask() == DirectionTraits<R>::mask
		   ||(std::cout << liberty8Black << std::endl,0)
		   );
  }
  {
    SimpleState state=CsaString(
"P1-KY-KE+GI+KA *  * +RY * -KY\n"
"P2 *  * -OU * -KI * +NK *  * \n"
"P3-FU * -GI-FU-FU-FU *  * -FU\n"
"P4 *  * -FU *  *  *  *  *  * \n"
"P5 *  *  *  * +KA *  *  *  * \n"
"P6 *  *  *  *  *  *  *  *  * \n"
"P7+FU * +FU+FU+FU+FU+FU * +FU\n"
"P8 *  * -NK * +OU *  *  *  * \n"
"P9+KY+KE * -HI * +KI+GI * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00GI\n"
"P-00KI\n"
"P-00KI\n"
"-\n"
).getInitialState();
    Liberty8<WHITE> liberty8White(state,state.getKingPosition<WHITE>());
    CPPUNIT_ASSERT(liberty8White.getMask()==
		   DirectionTraits<U>::mask
		   ||
		   (std::cout << liberty8White << std::endl,0)
		   );
  }
  {
    SimpleState state=CsaString(
"P1-KY-KE *  *  *  * +RY * -KY\n"
"P2 *  *  * -OU-KI * +NK *  * \n"
"P3-FU * -GI-FU-FU-FU *  * -FU\n"
"P4 *  * -FU *  *  *  *  *  * \n"
"P5 *  *  *  * +KA *  *  *  * \n"
"P6 *  *  *  *  *  *  *  *  * \n"
"P7+FU * +FU+FU+FU+FU+FU * +FU\n"
"P8 *  * -NK * +OU *  *  *  * \n"
"P9+KY+KE * -HI * +KI+GI * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00FU\n"
"P+00GI\n"
"P-00GI\n"
"P-00KI\n"
"P-00KI\n"
"P+00KA\n"
"+\n"
).getInitialState();
    Liberty8<WHITE> liberty8White(state,state.getKingPosition<WHITE>());
    CPPUNIT_ASSERT(liberty8White.getMask()==
		   DirectionTraits<L>::mask
		   ||
		   (std::cout << liberty8White << std::endl,0)
		   );
  }
  {
    // 竜が2方向に長い利きを持つ珍しい例
    SimpleState state=CsaString(
"P1+RY *  *  *  *  * -KA-KE-KY\n"
"P2 *  *  *  * +TO * -KI * -OU\n"
"P3 *  * -KE *  * -KI-GI-GI * \n"
"P4-FU *  *  * -FU-FU-FU-FU-FU\n"
"P5 * -FU+FU *  *  *  * +FU * \n"
"P6+FU+FU * +GI * +FU+FU * +FU\n"
"P7 *  *  *  *  * +KI+KE+GI+OU\n"
"P8+KY-TO *  *  *  *  * -RY * \n"
"P9 * +KE *  *  *  *  * -KI+KY\n"
"P+00FU\n"
"P-00FU\n"
"P+00KY\n"
"P+00KA\n"
"+\n"
).getInitialState();
    Liberty8<BLACK> liberty8White(state,state.getKingPosition<BLACK>());
    CPPUNIT_ASSERT(liberty8White.getMask()==
		   DirectionTraits<DR>::mask
		   ||
		   (std::cout << liberty8White << std::endl,0)
		   );
  }
}

template <typename State, typename State2, Player P>
static void checkKingLiberty8(State const& state, const State2& state2)
{
  Position kingPosition=state.template getKingPosition<P>();
  Liberty8<P> liberty(state,kingPosition);
  Liberty8<P> liberty2(state2,kingPosition);
  CPPUNIT_ASSERT_EQUAL(liberty.getMask(), liberty2.getMask());
  for(int i=0;i<8;i++){
    Direction dir=static_cast<Direction>(i);
    Position to=kingPosition-directionTable.getOffset<P>(dir);
    if(canMoveOn<P>(state.getPieceAt(to)) &&
       !state.template 
       hasEffectByWithRemove<PlayerTraits<P>::opponent>(to,kingPosition))
    {
      CPPUNIT_ASSERT((liberty.getMask()&(1<<i))!=0 ||
		     (std::cout << std::endl <<state << state.getPieceAt(kingPosition) << "," << dir << std::endl << to << "," << liberty <<std::endl,0)
		     );
      CPPUNIT_ASSERT((liberty2.getMask()&(1<<i))!=0);
    }
    else
    {
      CPPUNIT_ASSERT((liberty.getMask()&(1<<i))==0 ||
		     (std::cout << std::endl <<state << state.getPieceAt(kingPosition) << "," << dir << std::endl << to << "," << liberty <<std::endl,0)
		     );
      CPPUNIT_ASSERT((liberty.getMask()&(1<<i))==0);
    }
  }
}


template <typename State, typename State2>
static void testFile(const std::string& fileName)
{
  Record rec=CsaFile(fileName).getRecord();
  SimpleState state=rec.getInitialState();
  vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    State  state1(state);
    State2 state2(state);
    checkKingLiberty8<State,State2,BLACK>(state1, state2);
    checkKingLiberty8<State,State2,WHITE>(state1, state2);
    Move move=moves[i];
    state.doMove(move);
  }
}

void liberty8Test::testCsaFiles(){
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=100;
  if (isShortTest)
      count=10;
  std::string fileName;
  while((ifs >> fileName) && (++i<count)) {
    if(fileName == "") 
	break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testFile<SimpleState, NumEffectState>("../data/kifdat/" + fileName);
  }
}
