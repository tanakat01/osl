/* moveGenerator.cc
 */
#include "osl/search/moveGenerator.h"
#include "osl/search/searchState2.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/sortCaptureMoves.h"
#include "osl/search/quiescenceGenerator.h"
#include "osl/category/standardMoveGenerator.h"
#include "osl/category/breakThreatmate.h"
#include "osl/category/bigramPosition.h"
#include "osl/category/analyzer/categoryMoveVector.h"
#include "osl/move_generator/capture_.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_generator/promote_.h"
#include "osl/move_generator/addEffect_.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_generator/attackToPinned.h"
#include "osl/move_action/store.h"
#include "osl/move_classifier/check_.h"
#include "osl/move_classifier/kingOpenMove.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/effect_util/pin.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/additionalEffect.h"
#include "osl/eval/pieceEval.h"
#include "osl/neighboring8.h"
#include "osl/ptypeTable.h"
#include "osl/directionTraits.h"
#include "osl/boardTable.h"
#include <iostream>

// TODO
  // 詰めろ防ぎ失敗、打歩詰めの掃除

#ifndef NDEBUG
#  define SAFE_MOVE_ONLY
#endif

namespace osl
{
  namespace search
  {
    const CArray2d<MoveGenerator::generator_t, 2, MoveGenerator::FINISH> MoveGenerator::Generators = {{
      {
	0,
	&MoveGenerator::generateKingEscape<BLACK>,
	&MoveGenerator::generateTakeBack<BLACK>,
	&MoveGenerator::generateBreakThreatmate<BLACK>,
	&MoveGenerator::generateCapture<BLACK>,
	0,
	&MoveGenerator::generateTesuji<BLACK>,
	&MoveGenerator::generateAll<BLACK>,
      },
      {
	0,
	&MoveGenerator::generateKingEscape<WHITE>,
	&MoveGenerator::generateTakeBack<WHITE>,
	&MoveGenerator::generateBreakThreatmate<WHITE>,
	&MoveGenerator::generateCapture<WHITE>,
	0,
	&MoveGenerator::generateTesuji<WHITE>,
	&MoveGenerator::generateAll<WHITE>,
      }
    }};
    const CArray<const char *, MoveGenerator::FINISH> MoveGenerator::GeneratorNames = {{
      "INITIAL", "KING_ESCAPE", "TAKEBACK", "BREAK_THREATMATE", "TACTICAL", "SENTINEL", "TESUJI", "ALL", 
    }};
  }
}

/* ------------------------------------------------------------------------- */

osl::search::
MoveMarker::MoveMarker() : cur(1) 
{
  marker.fill(0);
}

void osl::search::
MoveMarker::clear() 
{
  ++cur;
  if (cur == 0) {
    marker.fill(0);
    cur = 1;
  }
}

bool osl::search::
MoveMarker::registerIfNew(const NumEffectState& state, Move m)
{
  value_t& val = marker(toIndex(m), pieceIndex(state, m));
  if (val == cur)
    return false;
  val = cur;
  return true;
}

bool osl::search::
MoveMarker::registered(const NumEffectState& state, Move m) const
{
  return marker(toIndex(m), pieceIndex(state, m)) == cur;
}

/* ------------------------------------------------------------------------- */

osl::search::
MoveGenerator::MoveGenerator() : record(0), progress(16)
{
}

int osl::search::
MoveGenerator::captureValue(Ptype ptype)
{
  if (! isPiece(ptype))
    return 0;
  int result 
    = eval::Ptype_Eval_Table.captureValue(newPtypeO(WHITE, ptype));
  assert(result >= 0);
  return result;
}

void osl::search::
MoveGenerator::init(int l, SimpleHashRecord *r, Progress32 pr,
		    const NumEffectState& state, Move hash_move,
		    bool quiesce) 
{
  assert(r);
  limit = l;
  record = r;
  cur_state = INITIAL;
  moves.clear();
  bad_capture.clear();
  max_see = cur_index = tried = 0;
  progress = pr;

  marker.clear();
  if (hash_move.isNormal())
    marker.registerMove(state, hash_move);
  my_pins = effect_util::Pin::make(state, state.getTurn());
  in_quiesce = quiesce;
}

void osl::search::
MoveGenerator::dump() const
{
  std::cerr << "generator " << cur_state << " index " << cur_index 
	    << " limit " << limit << " tried " << tried << "\n";
  std::cerr << moves.size() << "\n" << moves;
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
MoveGenerator::nextTacticalMoveWithGeneration(const SearchState2& state) 
{	
  assert(record);
  while (true) {
    assert(cur_index >= moves.size());
    if (cur_state == KING_ESCAPE && record->is_king_in_check) {
      cur_state = FINISH;
      break;
    }
    if (++cur_state >= TACTICAL_FINISH)
      break;
    // generate
    assert(Generators[playerToIndex(P)][cur_state]);
    (this->*Generators[playerToIndex(P)][cur_state])(state);
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    } 
  }
  return MoveLogProb();
}

template <osl::Player P>
const osl::MoveLogProb osl::search::
MoveGenerator::nextMoveWithGeneration(const SearchState2& state) 
{	
  assert(record);
  while (true) {
    assert(cur_index >= moves.size());
    if (++cur_state >= FINISH)
      break;
    // generate
    assert(Generators[playerToIndex(P)][cur_state]);
    (this->*Generators(playerToIndex(P), cur_state))(state);
    if (cur_index < moves.size()) {
      ++tried;
      return moves[cur_index++];
    } 
  }
  return MoveLogProb();
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateKingEscape(const SearchState2& sstate)
{
  if (! record->is_king_in_check) 
    return;
  using namespace move_action;

  const NumEffectState& state = sstate.state();
  const Piece king = state.getKingPiece<P>();
  assert(state.hasEffectBy(alt(P), king.position()));

  MoveVector src;
  Store store(src);
  move_generator::Escape<P,NumEffectState,Store>::
    generateMoves(state,king,store);

  if (src.size() == 1) {
    moves.push_back(MoveLogProb(src[0], 20));
    return;
  }

  SortCaptureMoves::sortByTakeBack(state, src);
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    int consume = 100;
    if (p->capturePtype() != PTYPE_EMPTY)
      consume = 50;
    else if (limit > 150
	     && state.hasEffectBy(alt(P), p->to())
	     && (state.countEffect(P, p->to()) + p->isDrop() < 2))
      consume = 150;
    moves.push_back(MoveLogProb(*p, consume));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateBreakThreatmate(const SearchState2& sstate)
{
  const NumEffectState& state = sstate.state();
  const category::CategoryEnv env(&state, limit, &sstate.history(), progress,
				  record);
  category::BreakThreatmate::generate(env, moves);
  for (size_t i=0; i<moves.size(); ++i)
    marker.registerMove(state, moves[i].getMove());
}

template <osl::Player P>
osl::Piece osl::search::
MoveGenerator::findAttacked1(const NumEffectState& state,
			     const PieceMask& my_pins, 
			     const PieceMask& op_pins) 
{  
  static const CArray<Ptype,7> ptypes = 
    {{ ROOK, BISHOP, GOLD, SILVER, KNIGHT, LANCE, PAWN }};
  Piece result;

  int highest = 0;
  for (size_t i=0; i<ptypes.size(); ++i) {
    const Ptype ptype = ptypes[i];
    for (int i=Ptype_Table.getIndexMin(ptype);
	 i<Ptype_Table.getIndexLimit(ptype); ++i) {
      const Piece p = state.getPieceOf(i);
      if (! p.isOnBoardByOwner<P>())
	continue;
      if (! state.hasEffectBy(alt(P), p.position()))
	continue;
      if (captureValue(p.ptype()) <= highest)
	continue;
      // TODO umm
      bool consider = (state.countEffect(P, p.position(), my_pins)
		       < state.countEffect(alt(P), p.position(), op_pins));
      if (! consider) {
	Piece attacker
	  = EffectUtil::cheapestPiece(alt(P), state, p.position());
	if (captureValue(attacker.ptype())
	    < captureValue(p.ptype()))
	  consider = true;
      }
      if (! consider)
	continue;
      highest = captureValue(p.ptype());
      result = p;
    }
    if (result.isPiece()
	&& (ptype == BISHOP || ptype == GOLD))
      return result;
  }
  return result;
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateTakeBack(const SearchState2& sstate)
{
  using namespace move_action;
  const Move last_move = sstate.lastMove();
  if (! last_move.isNormal())
    return;
  const Position last_to = last_move.to();
  
  const NumEffectState& state = sstate.state();
  MoveVector src;
  Store store(src);

  if (in_quiesce)
    quiesceCapture<P>(state, last_to, src);
  else
    move_generator::Capture<P>::generate(state, last_to, store);

  MoveLogProbVector good_moves;
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (marker.registered(state, *p)
	|| ShouldPromoteCut::canIgnoreMove<P>(*p))
      continue;
    int see = this->see(state, *p);
    if (state.hasEffectBy(alt(P), p->from()))
      see += 100;
    if (see > 0 || (see == 0 && in_quiesce)) {
      max_see = std::max(see, max_see);
      good_moves.push_back(MoveLogProb(*p, see));
    }  else if (! in_quiesce) {
      bad_capture.push_back(MoveLogProb(*p, see));
    } 
  }
  good_moves.sortByProbabilityReverse();
  for (size_t i=0; i<good_moves.size(); ++i) {    
    const Move m = good_moves[i].getMove();
#ifdef SAFE_MOVE_ONLY
    if (! m.isDrop() && m.ptype() != KING
	&& my_pins.test(state.getPieceOnBoard(m.from()).number())) {
      if (move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	continue;
    }
#endif
    int base_prob = 50;
    if (marker.registerIfNew(state, m))
      moves.push_back(MoveLogProb(m, base_prob));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateCapture(const SearchState2& sstate)
{
  using namespace move_action;

  const NumEffectState& state = sstate.state();
  MoveVector src;
  Store store(src);

  const PieceMask& op_pins = effect_util::Pin::make(state, alt(state.getTurn()));
  MoveLogProbVector good_moves;	// XXX logProb() を駒得の変わりに使う
  const Move last_move = sstate.lastMove();

  bool pawn_front_rook_generated = false;
  if (last_move.isNormal() && last_move.ptype() == ROOK
      && state.hasPieceOnStand<P,PAWN>()
      && (! state.isPawnMaskSet<P>(last_move.to().x()))) {
    Position front = last_move.to() + DirectionPlayerTraits<D,P>::offset();
    if (state.getPieceAt(front).isEmpty()
	&& state.countEffect(P, front) >= state.countEffect(alt(P), front)) {
      Move m(front, PAWN, P);
      assert(state.isAlmostValidMove<false>(m));
      src.push_back(m);
      pawn_front_rook_generated = true;
    }
  }
  
  Piece highest_attacked = findAttacked1<P>(state, my_pins, op_pins);
  Position escape_from = highest_attacked.position();
  int see_base = captureValue(highest_attacked.ptype());
  if (highest_attacked.isPiece()) {
    const Piece attacker = state.hasEffectPiece<PlayerTraits<P>::opponent>(escape_from);
    see_base = std::max(100, see_base - captureValue(attacker.ptype()));
    if (pawn_front_rook_generated
	&& attacker == state.getPieceAt(last_move.to())
	&& (DirectionPlayerTraits<U,P>::offset()
	    == Board_Table.getShortOffsetNotKnight(Offset32(attacker.position(), 
							    highest_attacked.position())))) {
      ;				// pawn_front_rook
    } else {
      QuiescenceGenerator<P>::escapeNormalPiece(state, highest_attacked, src); 
    }
  }
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (marker.registered(state, *p)
	|| ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
      continue;
    int see = this->see(state, *p);
    if (see >= 0) {
      good_moves.push_back(MoveLogProb(*p, see+see_base));
    }
  }
  src.clear();

  Position last_to;
  if (last_move.isNormal())
    last_to = sstate.lastMove().to();

  // TODO: 他に駒があれば歩を取る手は後回し
  // static const CArray<Ptype,7> ptypes = 
  // {{ ROOK, BISHOP, GOLD, SILVER, KNIGHT, LANCE, PAWN }};
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = state.getPieceOf(i);
    if (p.position() == last_to)
      continue;
    if (p.isOnBoardByOwner<PlayerTraits<P>::opponent>()) {
      if (in_quiesce)
	quiesceCapture<P>(state, p.position(), src);
      else
	move_generator::Capture<P>::generate(state, p.position(), store);
    }
  }
  move_generator::Promote<P,NumEffectState,Store>::generateMoves(state, store);

  bool promote_back_generated = false;
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (marker.registered(state, *p)
	|| ShouldPromoteCut::canIgnoreMove<P>(*p))
      continue;
    if (p->capturePtype() == PTYPE_EMPTY
	&& isMajor(p->ptype())	// 敵陣からの空なり
	&& p->from().template canPromote<P>()) {
      if (promote_back_generated)
	continue;
      if (! state.hasEffectBy(alt(P), p->to()))
	promote_back_generated = true;
    }
    int see = this->see(state, *p);
    if (p->from() == escape_from)
      see += see_base;
    if (see >= 0) {
      max_see = std::max(see, max_see);
      good_moves.push_back(MoveLogProb(*p, see));
    } else if (! in_quiesce) {
      bad_capture.push_back(MoveLogProb(*p, see));
    }
  }
  
  // ここ以降は分離して生成した方が良い可能性も
  const Player O = PlayerTraits<P>::opponent;
  if (last_move.isNormal()) {
    // 歩を受ける
    if (last_move.ptype() == PAWN) {
      const Position focus = last_move.to()
	+ DirectionPlayerTraits<U,O>::offset();
      if (focus.canPromote<O>()) {
	const Position target = focus
	  + DirectionPlayerTraits<U,O>::offset();
	if ((state.getPieceAt(target) == Piece::EMPTY()) // はみ出す可能性
	    && state.hasPieceOnStand<P,PAWN>()
	    && (! state.isPawnMaskSet<P>(target.x()))) {
	  good_moves.push_back(MoveLogProb(Move(target, PAWN, P), 300));
	}
      }
    }
  }
  // pin, add effect
  const Position my_king = state.getKingPosition<P>();
  const Position op_king = state.getKingPosition<O>();
  src.clear();
  if (! in_quiesce) {
    move_generator::AttackToPinned<P>::generate(state, store);
    if (last_move.isNormal() 
	&& (last_move.ptype() != KING)
	&& king8(state, last_move, my_king, op_king))
      move_generator::AddEffect<P,false>::generate(state, last_to, store);

    for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
      // 取る手，成る手は重複
      if (p->isPromote() || ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
	continue;
      const Position to = p->to();
      const Ptype captured = p->capturePtype();    
      if (captured != PTYPE_EMPTY)
	continue;
      const Ptype ptype = p->ptype();
      if (ptype == KING)
	continue;			// attack to pinned...

      const int defense = state.countEffect(alt(P),to,op_pins);
      int offense = state.countEffect(P,to,my_pins) + (p->isDrop() ? 1 : 0);
      if (defense >= offense)
	offense += AdditionalEffect::count2(state, to, P);
      if (defense > offense)
	continue;
      if (defense == offense) 
	if (ptype != PAWN)
	  continue;
      good_moves.push_back(MoveLogProb(*p, 300));
    }
  }
  // TODO: pinned to pinned

  good_moves.sortByProbabilityReverse();
  for (size_t i=0; i<good_moves.size(); ++i) {    
    // takeback, check
    const Move m = good_moves[i].getMove();
#ifdef SAFE_MOVE_ONLY
    if (! m.isDrop() && m.ptype() != KING
	&& my_pins.test(state.getPieceOnBoard(m.from()).number())) {
      if (move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	continue;
    }
#endif

    int base_prob = 200;
    if (move_classifier::Check<P>::isMember(state, m.ptype(), m.from(), m.to())
	|| (m.capturePtype() != PTYPE_EMPTY 
	    && Neighboring8Direct::hasEffect(state, m.ptypeO(), m.to(), op_king)))
      base_prob = 50;
    else if (good_moves[i].getLogProb() >= eval::PtypeEvalTraits<SILVER>::val*2)
      base_prob = 100;
    if (marker.registerIfNew(state, m))
      moves.push_back(MoveLogProb(m, base_prob));
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateTesuji(const SearchState2& sstate)
{
  if (in_quiesce)
    return;
  // TODO: original check?
  // TODO: more addEffect
  // 利きで負けているところを何とか、金銀飛車角のpin

  const NumEffectState& state = sstate.state();
  
  MoveVector src;
  // TODO: 自作
  const PieceMask& op_pins = effect_util::Pin::make(state, alt(state.getTurn()));
  const King8Info& king_info = record->qrecord.king8Info(state, op_pins);

  QuiescenceGenerator<P>::check(state, op_pins, (king_info.liberty() == 0),
				record->qrecord.sendOffPosition<P>(state), 
				src);
  for (size_t i=0; i<src.size(); ++i) {
    const Move m = src[i];
    if (marker.registerIfNew(state, m))
      moves.push_back(MoveLogProb(m, 200));
  }
  src.clear();
  
  QuiescenceGenerator<P>::dropMajorPiece(state, src);
  QuiescenceGenerator<P>::attackMajorPiece(state, op_pins, src); 
  // QuiescenceGenerator<P>::escapeAll(state, src, add_support_only); 
  const Move last_move = sstate.lastMove();
  const Position last_to = last_move.isNormal() ? last_move.to() : Position();
  QuiescenceGenerator<P>::escapeFromLastMove(state, last_move, src); 
  QuiescenceGenerator<P>::attackGoldWithPawn(state, op_pins, src); 
  QuiescenceGenerator<P>::attackSilverWithPawn(state, op_pins, src); 
  QuiescenceGenerator<P>::attackKnightWithPawn(state, op_pins, src); 
  if (max_see < eval::PtypeEvalTraits<KNIGHT>::val)
    QuiescenceGenerator<P>::advanceBishop(state, src); 
  QuiescenceGenerator<P>::attackKing8(state, op_pins, src); 

  const Move last2_move = sstate.lastMove(2);
  if (last2_move.isNormal()) {
    const Piece last_piece = state.getPieceOnBoard(last2_move.to());
    assert(last_piece.isPiece());
    if (last_piece.owner() == P) {
      QuiescenceGenerator<P>::utilizePromoted(state, last_piece,src); 
    }
  }
  const Position my_king = state.template getKingPosition<P>();
  if (record->threatmate().maybeThreatmate(P)
      || (! my_king.template canPromote<PlayerTraits<P>::opponent>())) //自陣以外
    QuiescenceGenerator<P>::kingWalk(state, src);

  if (1/*limit >= 400*/) {
    // advance pawn
    for (int i=Ptype_Table.getIndexMin(PAWN); i<Ptype_Table.getIndexLimit(PAWN); ++i) {
      const Piece pawn = state.getPieceOf(i);
      if (! (pawn.isOnBoardByOwner<P>() && pawn.ptype() == PAWN))
	continue;
      const Position head = pawn.position() + DirectionPlayerTraits<U,P>::offset();
      if (! state.hasEffectBy(alt(P), head)
	  || head.canPromote<P>()
	  || ! state.getPieceOnBoard(head).isEmpty())
	continue;
      bool consider = state.countEffect(P, head) > 1
	|| state.hasEffectByPtype<ROOK>(P, pawn.position())
	|| state.hasEffectByPtype<LANCE>(P, pawn.position());
      if (! consider) {
	const Position head2 = head + DirectionPlayerTraits<U,P>::offset();
	assert(head2.isOnBoard());
	if (state.hasEffectBy<P>(head2)
	    || ! state.hasEffectBy(alt(P), head2))
	  consider = true;
      }
      if (consider) {
	Move m(pawn.position(), head, PAWN, state.getPieceOnBoard(head).ptype(), false, P);
	assert(state.isAlmostValidMove<false>(m));
	src.push_back(m);
      }
    }
    // tataki
    if (state.hasPieceOnStand<P,PAWN>()
	&& last_move.isNormal() && last_move.capturePtype() == PAWN) {
      assert(! state.isPawnMaskSet<P>(last_to.x()));
      Position front = last_to + DirectionPlayerTraits<D,P>::offset();
      if (state.getPieceAt(front).isEmpty())
	src.push_back(Move(front, PAWN, P));
      
      Position back = last_to + DirectionPlayerTraits<U,P>::offset();
      Piece p=state.getPieceAt(back);
      while (true) {
	Position next_back = back + DirectionPlayerTraits<U,P>::offset();
	const Piece next_p = state.getPieceAt(next_back);
	if (next_p.isEdge())
	  break;
	if (p.isEmpty())
	  src.push_back(Move(back, PAWN, P));
	p = next_p;
	back = next_back;
      }
    }
  }

  int base_prob = 400;
  if (moves.size() < 1 && src.size() < 5)
    base_prob = 200;
  else if (moves.size() < 3 || src.size() < 5)
    base_prob = 350;
  if (base_prob <= limit) {
    for (size_t i=0; i<src.size(); ++i) {
      const Move m = src[i];
      int consumption = std::max(200,(int)(base_prob-src.size()+i));
#ifdef SAFE_MOVE_ONLY
      if (m.ptype() == KING && state.hasEffectBy(alt(P), m.to()))
	continue;
      if (! m.isDrop() && m.ptype() != KING
	  && my_pins.test(state.getPieceOnBoard(m.from()).number())) {
	if (move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	  continue;
      }
#endif
      if (consumption <= limit && marker.registerIfNew(state, m))
	moves.push_back(MoveLogProb(m, consumption));
    }
  }
  
  // bigram attack
  if (1/*limit >= 300*/) {
    MoveLogProbVector src;
    const category::CategoryEnv env(&state, limit, &sstate.history(), progress,
				    record);
    category::BigramAttack::generate(env, src);
    for (size_t i=0; i<src.size(); ++i) {
      Move m = src[i].getMove();
      if (! marker.registerIfNew(state, m))
	continue;
#ifdef SAFE_MOVE_ONLY
      if (! m.isDrop() && m.ptype() != KING
	  && my_pins.test(state.getPieceOnBoard(m.from()).number())) {
	if (move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	  continue;
      }
#endif
      if (src[i].getLogProb() <= limit)
	moves.push_back(src[i]);
    }
  }
  if (limit >= 200) {
    const bool has_silver = state.hasPieceOnStand<P,SILVER>();
    const bool has_gold = state.hasPieceOnStand<P,GOLD>();
    if (has_silver || has_gold) {
      for (size_t i=0; i<bad_capture.size(); ++i) {
	const Move m = bad_capture[i].getMove();
	if (! state.getPieceOnBoard(m.to()).isEmpty())
	  continue;
	// drop before bad promote
	if (state.hasEffectByPtype<GOLD>(alt(P), m.to())
	    || state.hasEffectByPtype<SILVER>(alt(P), m.to()) 
	    || state.hasEffectByPtype<KING>(alt(P), m.to())) {
	  if (has_silver) {
	    Move drop(m.to(), SILVER, P);
	    assert(state.isAlmostValidMove<false>(drop));
	    if (! marker.registerIfNew(state, drop))
	      continue;
	    moves.push_back(MoveLogProb(drop, 200));
	  }
	  if (has_gold) {
	    Move drop(m.to(), GOLD, P);
	    assert(state.isAlmostValidMove<false>(drop));
	    if (! marker.registerIfNew(state, drop))
	      continue;
	    moves.push_back(MoveLogProb(drop, 200));
	  }
	}
      }
    }
    for (size_t i=0; i<bad_capture.size(); ++i) {
      const Move m = bad_capture[i].getMove();
      if (! marker.registerIfNew(state, m))
	continue;
      if (m.ptype() == KING)
	continue;
#ifdef SAFE_MOVE_ONLY
      if (my_pins.test(state.getPieceOnBoard(m.from()).number())) {
	if (move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	  continue;
      }
#endif
      moves.push_back(MoveLogProb(m, 200));
    }
  }  
}

template <osl::Player P>
void osl::search::
MoveGenerator::quiesceCapture(const NumEffectState& state, Position to, MoveVector& out)
{
  MoveVector moves;
  move_action::Store store(moves);
  move_generator::Capture<P>::generate(state, to, store);
  int defense = state.countEffect(alt(P), to);
  int target_value = captureValue(state.getPieceOnBoard(to).ptype());
  for (MoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p) {
    int value = target_value;
    if (defense)
      value -= captureValue(p->oldPtype());
    if (value < 0)
      continue;
    out.push_back(*p);
  }
}

int osl::search::
MoveGenerator::see(const NumEffectState& state, Move m)
{
  return PieceEval::computeDiffAfterMoveForRP(state, m);
}

bool osl::search::
MoveGenerator::king8(const NumEffectState& state, Move m, Position my_king, Position op_king)
{
  if (Neighboring8::isNeighboring8(m.to(), my_king)
      || Neighboring8::isNeighboring8(m.to(), op_king)
      || (! m.isDrop()
	  && (Neighboring8::isNeighboring8(m.from(), my_king)
	      || Neighboring8::isNeighboring8(m.from(), op_king))))
    return true;
  if (Neighboring8Direct::hasEffect(state, m.ptypeO(), m.to(), my_king)
      || Neighboring8Direct::hasEffect(state, m.ptypeO(), m.to(), op_king))
    return true;
  return false;
}

int osl::search::
MoveGenerator::distancePenalty(const NumEffectState& state, Move m, Position my_king, Position op_king)
{
  if (king8(state, m, my_king, op_king))
    return 0;
  // consider neighboring25?
  const int x = m.to().x();
  int y = m.to().y();
  if (m.ptype() == KNIGHT || m.ptype() == LANCE)
    y += (m.player() == BLACK ? +2 : -2);
  else
    y += (m.player() == BLACK ? +1 : -1);
  return std::min((abs(my_king.x()-x)+abs(my_king.y()-y)),
		  (abs(op_king.x()-x)+abs(op_king.y()-y)))*32;
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const SearchState2& sstate)
{
  const NumEffectState& state = sstate.state();
  MoveLogProbVector all;
  const category::CategoryEnv env(&state, limit,
				  &sstate.history(), progress,
				  record);
  category::StandardClassifier::generate(env, all);
  all.sortByProbability();
  for (size_t i=0; i<all.size(); ++i) {
    const Move m = all[i].getMove();
    if (ShouldPromoteCut::canIgnoreAndNotDrop<P>(m))
      continue;
    if (all[i].getLogProb() <= limit
	&& marker.registerIfNew(state, m)) {
#ifdef SAFE_MOVE_ONLY
      if (! m.isDrop()) {
	if (my_pins.test(state.getPieceOnBoard(m.from()).number())
	    && move_classifier::KingOpenMove<P>::isMember(state, m.ptype(), m.from(), m.to()))
	  continue;
	if (m.ptype() == KING && state.hasEffectBy(alt(P), m.to()))
	  continue;
      }
#endif
      moves.push_back(all[i]);
    }
  }
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAllExp(const SearchState2& sstate)
{
  const NumEffectState& state = sstate.state();
  if (limit < 600)
    return;

  const HistoryTable& history_table = sstate.historyTable();
  const PieceMask& op_pins = effect_util::Pin::make(state, alt(state.getTurn()));
  
  MoveVector src;
  GenerateAllMoves::generate(P, state, src);

  const Player O = PlayerTraits<P>::opponent;

  const Position my_king = state.getKingPosition<P>();
  const Position op_king = state.getKingPosition<O>();

  MoveLogProbVector all_moves;	// XXX logProb() を駒得の変わりに使う
  for (MoveVector::const_iterator p=src.begin(); p!=src.end(); ++p) {
    if (! marker.registerIfNew(state, *p))
      continue;
    if (ShouldPromoteCut::canIgnoreAndNotDrop<P>(*p))
      continue;

    if (p->ptype() == KING) {
      if (state.hasEffectBy(alt(P), p->to()))
	continue;
    }
#ifdef SAFE_MOVE_ONLY
    else if (! p->isDrop() && my_pins.test(state.getPieceOnBoard(p->from()).number())) {
      if (move_classifier::KingOpenMove<P>::isMember(state, p->ptype(), p->from(), p->to()))
	continue;
    }
#endif

    int count = static_cast<int>(history_table.count(*p)/64/128); // at least 200*200 if registered

    const int defense = state.countEffect(O, p->to(), op_pins);
    int attack = state.countEffect(P, p->to(), my_pins)
      + p->isDrop();
    if (attack <= defense)
      attack += AdditionalEffect::count2(state, p->to(), P);
    const bool major_piece_effect = 
      state.hasEffectByPtype<BISHOP>(P, p->from())
      || state.hasEffectByPtype<ROOK>(P, p->from());
    if (defense >= attack
	&& p->ptype() != PAWN
	&& ! major_piece_effect)
      count -= p->isDrop() ? 200 : 100;
    else if (defense > 0)
      count += 100;		// TODO: 取れらないaddEffect
    // redundant drops
    if (p->isDrop()) {
      count -= distancePenalty(state, *p, my_king, op_king);
      if (isMajorBasic(p->ptype())) {
	if (! p->to().template canPromote<P>())
	  count -= 200;
      }
      else if (p->ptype() == PAWN) {
	if (! state.hasEffectBy(O, p->to())) {
	  const Position head = p->to() + DirectionPlayerTraits<U,P>::offset();
	  assert(head.isOnBoard());
	  if (! state.hasEffectBy(O, head)
	      && state.getPieceOnBoard(head).isEmpty()
	      && ! head.template canPromote<P>())
	    count -= 300;
	}
      }
    } else {
      // move
      count -= distancePenalty(state, *p, my_king, op_king)/2;
      if (p->ptype() == GOLD || p->ptype() == SILVER || p->ptype() == KING)
	count += 50;
      if (isMajor(p->ptype()))
	count += 60;
      if (major_piece_effect)
	count += 100;
    }

    all_moves.push_back(MoveLogProb(*p, count));
  }
  all_moves.sortByProbabilityReverse();
  for (size_t i=0; i<all_moves.size(); ++i) {
    const Move m = all_moves[i].getMove();
    int consumption = std::min(350, 200+(int)moves.size()*32) +i*2;
    // NOTE: check は探索で延長
    if (m.capturePtype() != PTYPE_EMPTY)
      consumption = 200;
    else if (! m.isDrop() && state.hasEffectBy(O, m.from()))
      consumption -= 100;
    if (consumption <= limit)
      moves.push_back(MoveLogProb(m, consumption));
  }
}

void osl::search::
MoveGenerator::generateAll(Player P, const SearchState2& state, 
			   category::analyzer::CategoryMoveVector& out)
{
  assert(moves.size() == 0);

  for (int i=0; i<FINISH; ++i) {
    if (! Generators[playerToIndex(P)][i])
      continue;
    (this->*Generators[playerToIndex(P)][i])(state);
    out.push_front(category::analyzer::CategoryMoves(moves, GeneratorNames[i]));
    moves.clear();    
  }
  out.reverse();
}

template <osl::Player P>
void osl::search::
MoveGenerator::generateAll(const SearchState2& state, MoveLogProbVector& out) 
{
  for (MoveLogProb m = nextTacticalMove<P>(state);
       m.validMove(); m = nextTacticalMove<P>(state)) {
    out.push_back(m);
  }
  for (MoveLogProb m = nextMove<P>(state); m.validMove(); 
       m = nextMove<P>(state)) {
    out.push_back(m);
  }
}

void osl::search::
MoveGenerator::generateAll(Player P, const SearchState2& state, MoveLogProbVector& out) 
{
  if (P==BLACK)
    generateAll<BLACK>(state, out);
  else
    generateAll<WHITE>(state, out);
}

namespace osl
{
  namespace search
  {
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<BLACK>(const SearchState2&);
    template const MoveLogProb MoveGenerator::nextMoveWithGeneration<WHITE>(const SearchState2&);

    template const MoveLogProb MoveGenerator::nextTacticalMoveWithGeneration<BLACK>(const SearchState2&);
    template const MoveLogProb MoveGenerator::nextTacticalMoveWithGeneration<WHITE>(const SearchState2&);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
