#include "kisenTest.h"
#include "osl/apply_move/applyMove.h"
#include <iostream>
#include <iterator>
using namespace osl;
extern bool isShortTest;

void kisenTest::setUp(){
}

const char *filename = OSL_DATADIR "kisen/01.kif";

void kisenTest::testShow(){
  KisenFile kisenFile(filename);
  moves = kisenFile.getMoves(0);  
  CPPUNIT_ASSERT( !moves.empty() );
  if (! isShortTest)
      copy(moves.begin(), moves.end(), 
	   std::ostream_iterator<Move>( std::cout , "\n" ));
}

void kisenTest::testConsistent(){
  KisenFile kisenFile(filename);
  extern bool isShortTest;
  const size_t count=isShortTest ? (size_t)100u : std::min((size_t)10000u, kisenFile.size());
  for (size_t i=0;i<count;i++) {
    if (i==172518) 
      continue;
    SimpleState state=kisenFile.getInitialState();
    vector<Move> moves=kisenFile.getMoves(i);
    for (size_t j=0;j<moves.size();j++) {
      ApplyMoveOfTurn::doMove(state, moves[j]);
      CPPUNIT_ASSERT(state.isConsistent(true));
    }
  }
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
