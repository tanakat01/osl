/* speculativeAllMoves.cc
 */
#include "osl/game_playing/speculativeAllMoves.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/searchPlayer.h"
#include "osl/search/timeControl.h"
#include "osl/search/searchRecorder.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/searchMoveVector.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/standardMoveGenerator.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/misc/realTime.h"
#include "osl/record/csa.h"
#include "osl/sennichite.h"
#include "osl/misc/lightMutex.h"
#include <boost/thread.hpp>
#include <exception>
#include <iostream>
#include <ctime>
#include <unistd.h>

osl::game_playing::SpeculativeAllMoves::
ResultVector::ResultVector()
{
}

osl::game_playing::SpeculativeAllMoves::
ResultVector::~ResultVector()
{
}

void osl::game_playing::SpeculativeAllMoves::ResultVector::
add(Move prediction, const MoveWithComment& result)
{
  Mutex::scoped_lock lk(mutex);
  data.push_back(std::make_pair(prediction, result));
}
const osl::game_playing::MoveWithComment* osl::game_playing::SpeculativeAllMoves::ResultVector::
find(Move prediction) const
{
  Mutex::scoped_lock lk(mutex);
  for (vector_t::const_iterator p=data.begin(); p!=data.end(); ++p) {
    if (p->first == prediction)
      return &p->second;
  }
  return 0;
}
void osl::game_playing::SpeculativeAllMoves::ResultVector::
clear()
{
  Mutex::scoped_lock lk(mutex);
  data.clear();
}

/* ------------------------------------------------------------------------- */

struct osl::game_playing::SpeculativeAllMoves::SearchAllMoves::StatusLock
{
  volatile Status& status;
  StatusLock(volatile Status *s) : status(*s)
  {
    status = RUNNING;
  }
  ~StatusLock()
  {
    status = FINISHED;
  }
};

struct osl::game_playing::SpeculativeAllMoves::SearchAllMoves::Generator
{
  GameState& state;
  SearchPlayer& player;
  MoveVector moves;
  int index;
  Generator(GameState& s, SearchPlayer& p) : state(s), player(p), index(-1)
  {
  }
  const Move bestMove()
  {
    try
    {
      MoveWithComment result = player.selectBestMove(state, 1, 0);
      return result.move;
    }
    catch (std::exception& e)
    {
      std::cerr << "Generator::bestMove " << e.what() << "\n";
    }
    return Move::INVALID();
  }
  void generateOtherMoves()
  {
    using namespace search;
    SearchMoveSet move_set;
    const category::CategoryEnv env(&state.state(), 1000, 
				    &state.moveHistory());
    CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, move_set);
    LegalMoves::generate(state.state(), moves);
    SearchMoveVector all_moves;
    {
      const Player turn = state.state().getTurn();
      const bool my_king_in_check
	= state.state().hasEffectBy(alt(turn),
				    state.state().getKingPosition(turn));
      SearchMoveSet::range r(move_set);
      for (SearchMoveSet::iterator p=r.first; p!=r.last; ++p)
      {
	if (! my_king_in_check)
	  if (p->getMove().isPass()
	      || ShouldPromoteCut::canIgnoreAndNotDrop(p->getMove()))
	    continue;
	if (std::find(moves.begin(), moves.end(), p->getMove()) == moves.end())
	  continue;
	all_moves.push_back(&*p);
      }
    }
    all_moves.sortByProbability();
    for (SearchMoveVector::const_iterator p=all_moves.begin(); p!=all_moves.end();
	 ++p)
    {
      moves.push_back((*p)->getMove());
    }
  }
  const Move nextMove()
  {
    if (index < 0)
    {
      const Move best_move = bestMove();
      if (best_move.isNormal())
	moves.push_back(best_move);
      generateOtherMoves();
    }
    ++index;
    if (index < (int)moves.size())
      return moves[index];
    return Move::INVALID();
  }
};

osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::SearchAllMoves(ResultVector& r)
  : results(r), current_move(Move::INVALID()), status(INITIAL), stop_flag(false)
{
}

osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::~SearchAllMoves()
{
}

void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::setUp(const GameState& main_state,
		      const SearchPlayer& main_player)
{
  player.reset();
  try
  {
    player.reset(dynamic_cast<SearchPlayer*>(main_player.clone()));
    player->setVerbose(false);
    state = main_state.clone();
    generator.reset(new Generator(*state, *player));
  }
  catch (std::exception& e)
  {
    player.reset();
    std::cerr << "setUp " << e.what() << "\n";
  }
}

void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::run()
{
  if (! player)
    return;
  
  StatusLock lk(&status);
  while (true) 
  {
    if (stop_flag)
      return;
    Move prediction = generator->nextMove();
    if (! prediction.isNormal())
      return;
    if (stop_flag)
      return;
    const MoveWithComment result = testMove(prediction);
    results.add(prediction, result);
  }
}

const osl::game_playing::MoveWithComment osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::testMove(Move predicted_move)
{
  {
    Mutex::scoped_lock lk(mutex);
    current_move = predicted_move;
  }
  assert(state);
  state->pushMove(predicted_move);
  assert(player);
  player->pushMove(predicted_move);
  MoveWithComment result(Move::INVALID());
  std::cerr << "prediction " << record::csa::show(predicted_move) << " ";
  try
  {
    result = player->selectBestMove(*state, -1, -1); // infinity
    std::cerr << record::csa::show(result.move) << "\n";
  }
  catch (std::exception& e)
  {
    // TODO table full ¤Ïclear?
    std::cerr << "error in thread " << e.what() << "\n";
  }
  catch (...)
  {
    std::cerr << "error in threa\n";
  }
  state->popMove();
  player->popMove();
  {
    Mutex::scoped_lock lk(mutex);
    current_move = Move::INVALID();
  }
  return result;
}

void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::stopOtherThan(Move the_move)
{
  stop_flag = true;
  if (currentMove() != the_move)
    stopNow();
  else
  {
    std::cerr << "match " << record::csa::show(the_move) << "\n";
    assert(player);
    player->setVerbose(true);
  }
}
      
void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::stopNow()
{
  stop_flag = true;
  waitRunning();
  if (player && status != FINISHED)
  {
    const bool success
      = player->stopSearchNow();
    if (! success)
      std::cerr << "stop search failed\n";
  }
}

void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::waitRunning()
{
  while (status == INITIAL)
  {
    if (!player)
      return;
    timespec rq = { 0, 20000000 }, rm;
    while (nanosleep(&rq, &rm) == -1) 
    {
      rq = rm;
    }
  }
}

void osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::setStopSchedule(const misc::RealTime& timer)
{
  if (player && status != FINISHED)
  {
    waitRunning();
    player->setStopSchedule(timer);
  }
}

const osl::Move osl::game_playing::SpeculativeAllMoves::
SearchAllMoves::currentMove() const
{
  Mutex::scoped_lock lk(mutex);
  return current_move;
}

/* ------------------------------------------------------------------------- */


struct osl::game_playing::SpeculativeAllMoves::Runner
{
  SpeculativeAllMoves *parent;
  Runner(SpeculativeAllMoves *p) : parent(p)
  {
  }
  void operator()()
  {
    parent->searcher->run();
  }
};

osl::game_playing::SpeculativeAllMoves::
SpeculativeAllMoves()
  : results(new ResultVector())
{
}

osl::game_playing::
SpeculativeAllMoves::~SpeculativeAllMoves()
{
}

void osl::game_playing::SpeculativeAllMoves::
startSpeculative(const boost::shared_ptr<GameState> state,
		 const SearchPlayer& main_player)
{
  try
  {
    results->clear();
    searcher.reset(new SearchAllMoves(*results));
    searcher->setUp(*state, main_player);
    thread.reset(new boost::thread(Runner(this)));
  }
  catch (std::exception& e)
  {
    std::cerr << "startSpeculative " << e.what();
    searcher.reset();
  }
}

void osl::game_playing::SpeculativeAllMoves::
stopOtherThan(Move the_move)
{
  if (searcher)
    searcher->stopOtherThan(the_move);
}

void osl::game_playing::SpeculativeAllMoves::
stopAll()
{
  if (searcher)
    searcher->stopNow();
}

const osl::game_playing::MoveWithComment
osl::game_playing::SpeculativeAllMoves::
waitResult(Move last_move, const int wait_for,
	   SearchPlayer& main_player)
{
  if (! searcher)
    return MoveWithComment(Move::INVALID());

  const time_t start_time = time(0);
  assert(last_move.isNormal());
  const MoveWithComment *result = 0;
  const time_t stop_time = start_time + wait_for;
  bool stop_called = false;

  if (searcher->isFinished())
  {
    if ((result = results->find(last_move)))
      goto found;
    return MoveWithComment(Move::INVALID());
  }
  
  searcher->setStopSchedule(misc::RealTime(wait_for));

  while (true)
  {
    if ((result = results->find(last_move)))
      break;
    assert(searcher);
    if (searcher->isFinished())
      return MoveWithComment(Move::INVALID());
    
    if (! stop_called)
    {
      time_t now = time(0);
      if (now >= stop_time)
      {
	stop_called = true;
	searcher->stopNow();
	continue;
      }
    }
    timespec rq = { 1, 0 }, rm;
    nanosleep(&rq, &rm);
  }
found:
  if (result->move.isNormal()) {
    SearchPlayer *player = searcher->currentPlayer();
    if (player)
      main_player.swapTable(*player);
  }
  return *result;
}
  
void osl::game_playing::SpeculativeAllMoves::
selectBestMoveCleanUp()
{
  if (! thread)
    return;
    
  thread->join();
  thread.reset();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
