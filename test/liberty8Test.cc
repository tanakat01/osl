#include "osl/liberty8.h"
#include "osl/pawnMaskState.h"
#if 1
typedef osl::SimpleState test_state_t;
#endif
#include "osl/record/csaString.h"
#include "osl/record/csa.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class liberty8Test : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( liberty8Test );
  CPPUNIT_TEST( testBasic );
  CPPUNIT_TEST( testCsaFiles );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testBasic();
  void testCsaFiles();
};

using namespace osl;
using namespace osl::record;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(liberty8Test);

void liberty8Test::testBasic(){
  {
    PawnMaskState pState=CsaString(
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
    SimpleState state(pState);
    Liberty8<WHITE> liberty8White(state,state.getKingPosition<WHITE>());
    CPPUNIT_ASSERT(liberty8White.getMask()==
		   DirectionTraits<U>::mask
		   ||
		   (std::cout << liberty8White << std::endl,0)
		   );
  }
  {
    PawnMaskState pState=CsaString(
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
    SimpleState state(pState);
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
}

template<typename State,Player P>
static void checkKingLiberty8(State const& state){
  Position kingPosition=state.template getKingPosition<P>();
  Liberty8<P> liberty(state,kingPosition);
  for(int i=0;i<8;i++){
    Direction dir=static_cast<Direction>(i);
    Position to=kingPosition-directionTable.getOffset<P>(dir);
    if(canMoveOn<P>(state.getPieceAt(to)) &&
       !state.template 
       hasEffectByWithRemove<PlayerTraits<P>::opponent>(to,kingPosition))
      CPPUNIT_ASSERT((liberty.getMask()&(1<<i))!=0 ||
		     (std::cout << std::endl <<state << state.getPieceAt(kingPosition) << "," << dir << std::endl << to << "," << liberty <<std::endl,0)
		     );
    else
      CPPUNIT_ASSERT((liberty.getMask()&(1<<i))==0 ||
		     (std::cout << std::endl <<state << state.getPieceAt(kingPosition) << "," << dir << std::endl << to << "," << liberty <<std::endl,0)
		     );
  }
}


template<typename State>
static void testFile(const std::string& fileName)
{
  Record rec=CsaFile(fileName).getRecord();
  PawnMaskState state=rec.getInitialState();
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    State eState(state);
    checkKingLiberty8<State,BLACK>(eState);
    checkKingLiberty8<State,WHITE>(eState);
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
    testFile<test_state_t>("../data/kifdat/" + fileName);
  }
}
