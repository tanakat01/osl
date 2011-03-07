/* numEffectState.cc
 */
#include "osl/state/numEffectState.h"
#include "osl/state/numEffectState.tcc"
#include "osl/state/simpleState.tcc"
#include "osl/effect/numSimpleEffect.tcc"

#include <iostream>
#include <emmintrin.h>
typedef __v2di v2di;

bool osl::state::operator==(const NumEffectState& st1,
			    const NumEffectState& st2)
{
  assert(st1.isConsistent(true));
  assert(st2.isConsistent(true));
  if (!(st1.effects == st2.effects)) 
    return false;
  if (!(st1.pieces_onboard == st2.pieces_onboard)) 
    return false;
  if (!(st1.promoted == st2.promoted)) 
    return false;
  if (!(st1.pin_or_open == st2.pin_or_open)) 
    return false;
  if (!(st1.king_mobility == st2.king_mobility)) 
    return false;
  return (static_cast<const SimpleState&>(st1)
	  == static_cast<const SimpleState&>(st2));
}

const osl::checkmate::King8Info osl::state::
NumEffectState::king8Info(Player king) const
{
  return King8Info(Iking8Info(king));
}

template<osl::Player P>
void osl::state::NumEffectState::makeKing8Info()
{
  const Player altP=PlayerTraits<P>::opponent;
#ifdef ALLOW_KING_ABSENCE
  if (kingSquare<P>().isPieceStand())
    return;
#endif
  king8infos[P]=King8Info::make<altP>(*this,kingSquare<P>()).value;
}

osl::state::
NumEffectState::NumEffectState(const SimpleState& st) 
  : SimpleState(st),effects(st)
{
  pieces_onboard[0].resetAll();
  pieces_onboard[1].resetAll();
  promoted.resetAll();
  effects.effected_mask[0].resetAll();
  effects.effected_mask[1].resetAll();
  effects.effected_changed_mask[0].resetAll();
  effects.effected_changed_mask[1].resetAll();
  for(int num=0;num<40;num++){
    Piece p=pieceOf(num);
    if (p.isOnBoard()){
      pieces_onboard[p.owner()].set(num);
      if (p.isPromoted())
	promoted.set(num);
      for(int i=0;i<2;i++){
	Player pl=indexToPlayer(i);
	if(hasEffectBy(pl,p.square()))
	{
	  effects.effected_mask[i].set(num);
	  effects.effected_changed_mask[i].set(num);
	}
      }
    }
  }
  makePinOpen(BLACK);
  makePinOpen(WHITE);
  if(kingSquare<BLACK>().isOnBoard())
    makeKing8Info<BLACK>();
  if(kingSquare<WHITE>().isOnBoard())
    makeKing8Info<WHITE>();
}
osl::state::
NumEffectState::~NumEffectState() 
{
}

const osl::Piece osl::state::
NumEffectState::selectCheapPiece(PieceMask effect) const
{
  if (! effect.any())
    return Piece::EMPTY();
  mask_t pieces = effect.selectBit<PAWN>(), ppieces;
  if (pieces.any()) 
  {
    ppieces = pieces & promoted.getMask<PAWN>();
    pieces &= ~ppieces;
    if (pieces.any())
      return pieceOf(pieces.bsf()+PtypeFuns<PAWN>::indexNum*32);
    return pieceOf(ppieces.bsf()+PtypeFuns<PAWN>::indexNum*32);
  }
  pieces = effect.selectBit<LANCE>();
  if (pieces.any()) 
  {
    ppieces = pieces & promoted.getMask<LANCE>();
    pieces &= ~ppieces;
    if (pieces.any())
      return pieceOf(pieces.bsf()+PtypeFuns<LANCE>::indexNum*32);
    return pieceOf(ppieces.bsf()+PtypeFuns<LANCE>::indexNum*32);
  }
  mask_t king = effect.selectBit<KING>();
  effect.clearBit<KING>();
  if (effect.none())
    return pieceOf(king.bsf()+PtypeFuns<KING>::indexNum*32);
  // depends on current piece numbers: <FU 0>, KE 18, GI 22, KI 26, <OU 30>, <KY 32>, KA 36, HI 38, 
#if OSL_WORDSIZE == 64
  const int index = 0;
#else
  const int index = effect.getMask(0).any() ? 0 : 1;
#endif
  ppieces = effect.getMask(index) & promoted.getMask(index);
  pieces = effect.getMask(index) & ~ppieces;
  const int num = pieces.any() 
    ? (ppieces.any() ? std::min(pieces.bsf(),ppieces.bsf()) : pieces.bsf()) 
    : ppieces.bsf();
  return pieceOf(num + index*32);
}

const osl::Piece osl::state::
NumEffectState::findThreatenedPiece(Player P) const
{
  assert(! inCheck(P));
  PieceMask pieces = piecesOnBoard(P) & effectedMask(alt(P));
  PieceMask nolance = pieces; nolance.clearBit<LANCE>();
  int pp=-1, npp=-1, ret=-1;
  const int lance_index = PtypeFuns<LANCE>::indexNum; // 64bit: 0, 32bit: 1
  for (int i=lance_index; i>=0; --i) {
    mask_t all = nolance.getMask(i);
    mask_t promoted = all & promotedPieces().getMask(i);
    mask_t notpromoted = all & ~promoted;
    if (promoted.any()) {
      pp = promoted.bsr() + i*32;
      notpromoted &= ~Ptype_Table.getMaskLow(Piece_Table.getPtypeOf(pp));
    }
    if (notpromoted.any())
      npp = notpromoted.bsr() + i*32;
    ret = std::max(pp, npp);
    if (ret >= PtypeTraits<KNIGHT>::indexMin)
      return pieceOf(ret);  
  }
  mask_t lance = pieces.selectBit<LANCE>();
  if (lance.any()) {
    mask_t plance = lance & promotedPieces().getMask(lance_index);
    if (plance.any())
      return pieceOf(plance.bsr()+lance_index*32);
    return pieceOf(lance.bsr()+lance_index*32);
  }
  if (ret >= 0) {
    assert(Piece_Table.getPtypeOf(ret) == PAWN);
    return pieceOf(ret);
  }
  return Piece::EMPTY();
}

void osl::state::NumEffectState::
doSimpleMove(Square from, Square to, int promoteMask)
{
  Piece oldPiece;
  int num;
  PtypeO oldPtypeO, newPtypeO;
  CArray<PieceMask,2> pin_or_open_backup;
  KingMobility king_mobility_backup;
  PieceMask promoted_backup;
  CArray<PieceMask,2> effected_mask_backup;
  CArray<PieceMask,2> effected_changed_mask_backup;
  CArray<uint64_t,2> king8infos_backup;
  mobility::MobilityTable mobilityTable;
  if (turn()==BLACK){
    apply_move::ApplyDoUndoSimpleMove<BLACK,NumEffectState >
      ::prologue(*this, from, to, promoteMask, 
		 oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_or_open_backup, king_mobility_backup,
		 promoted_backup, effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  else{
    apply_move::ApplyDoUndoSimpleMove<WHITE,NumEffectState >
      ::prologue(*this, from, to, promoteMask, 
		 oldPiece, num, oldPtypeO, newPtypeO, 
		 pin_or_open_backup, king_mobility_backup,
		 promoted_backup, effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  if (promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit)
    clearPawn(turn(),from);
}
void osl::state::NumEffectState::
doCaptureMove(Square from, Square to, Piece target, int promoteMask)
{
  Piece oldPiece;
  PtypeO oldPtypeO, capturePtypeO, newPtypeO;
  int num0, num1, num1Index;
  mask_t num1Mask;
  CArray<PieceMask,2> pin_or_open_backup;
  KingMobility king_mobility_backup;
  PieceMask promoted_backup;
  CArray<PieceMask,2> effected_mask_backup;
  CArray<PieceMask,2> effected_changed_mask_backup;
  CArray<uint64_t,2> king8infos_backup;
  mobility::MobilityTable mobilityTable;
  if(turn()==BLACK){
    apply_move::ApplyDoUndoCaptureMove<BLACK,NumEffectState >
      ::prologue(*this, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_or_open_backup, king_mobility_backup,
		 promoted_backup, effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  else{
    apply_move::ApplyDoUndoCaptureMove<WHITE,NumEffectState >
      ::prologue(*this, from, to, target, promoteMask, oldPiece, oldPtypeO, 
		 capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
		 pin_or_open_backup, king_mobility_backup,
		 promoted_backup, effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  const Ptype capturePtype=target.ptype();
  if (capturePtype==PAWN)
    clearPawn(alt(turn()),to);
  if (promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
    clearPawn(turn(),from);
}

void osl::state::NumEffectState::
doDropMove(Square to,Ptype ptype)
{
  Piece oldPiece;
  PtypeO ptypeO;
  int num, numIndex;
  mask_t numMask;
  CArray<PieceMask,2> pin_or_open_backup;
  KingMobility king_mobility_backup;
  CArray<PieceMask,2> effected_mask_backup;
  CArray<PieceMask,2> effected_changed_mask_backup;
  CArray<uint64_t,2> king8infos_backup;
  mobility::MobilityTable mobilityTable;
  if(turn()==BLACK){
    apply_move::ApplyDoUndoDropMove<BLACK,NumEffectState >
      ::prologue(*this, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, 
		 pin_or_open_backup, king_mobility_backup,
		 effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  else{
    apply_move::ApplyDoUndoDropMove<WHITE,NumEffectState >
      ::prologue(*this, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, 
		 pin_or_open_backup, king_mobility_backup,
		 effected_mask_backup, effected_changed_mask_backup,king8infos_backup,mobilityTable);
  }
  if (ptype==PAWN)
    setPawn(turn(),to);
}

#ifndef MINIMAL
bool osl::state::NumEffectState::isConsistent(bool showError) const
{
  if (!SimpleState::isConsistent(showError)) 
  {
    if (showError)
      std::cerr << "error before effect\n";
    return false;
  }
  effect::NumSimpleEffectTable effects1(*this);
  if (!(effects1==effects))
  {
    if (showError)
    {
      std::cerr << "Effect error 1" << std::endl;
      std::cerr << *this;
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--)
	{
	  Square pos(x,y);
	  if (!(effects1.effectAt(pos)==effects.effectAt(pos)))
	  {
	    std::cerr << pos << ",real=" << effects.effectAt(pos) << ",ideal=" << effects1.effectAt(pos) << std::endl;
	  }
	}
      for(int num=0;num<=39;num++){
	for(int i=0;i<8;i++){
	  Direction d=static_cast<Direction>(i);
	  if(effects.effectedNumTable[num][d]!=effects1.effectedNumTable[num][d]){
	    std::cerr << "piece=" << pieceOf(num) << ",num=" << num << ",d=" << d << ",v1=" << effects.effectedNumTable[num][d] << ",v2=" << effects1.effectedNumTable[num][d] << std::endl;
	  }
	}
      }
      std::cerr << effects.effectedNumTable << std::endl;
    }
    return false;
  }
  for (int z=0; z<2; ++z) {
    const Player p = indexToPlayer(z);
#ifdef ALLOW_KING_ABSENCE
    if (kingSquare(p).isPieceStand())
      continue;
#endif
    const PieceMask pin2 = effect_util::Pin::make(*this, p);
    if (pin(p) != pin2) {
      if (showError)
	std::cerr << "pin for " << p << " differs " << pin(p) << " " << pin2 << "\n";
      return false;
    }
    King8Info king8info2 = King8Info::make(alt(p), *this);
    if (King8Info(Iking8Info(p)).value != king8info2.value) {
      if (showError)
	std::cerr << "king8info for " << p << " differs \n" << King8Info(Iking8Info(p)) << "\n" << king8info2 << "\n";
      return false;
    }      
  }
  for (int i=0; i<Piece::SIZE; ++i) {
    const Piece p = pieceOf(i);
    if (p.isOnBoard()) {
      if (promoted.test(i) != p.isPromoted()) {
	if (showError)
	  std::cerr << "promoted differs " << p << " " << promoted << " " << promoted.test(i) << "\n";
	return false;
      }
    }
  }
  return true;
}
#endif

bool osl::state::NumEffectState::isConsistent(const NumEffectState& prev, Move moved, bool show_error) const
{
#ifdef MINIMAL
  show_error=false;
#endif
  // test changedEffects
  const CArray<BoardMask,2> changed_squares
    = {{ changedEffects(BLACK), changedEffects(WHITE) }};
  const BoardMask changed_all = changed_squares[BLACK] | changed_squares[WHITE];
  CArray<BoardMask, Piece::SIZE> each_effect, prev_effect;
  for (int i=0; i<Piece::SIZE; ++i) {
    each_effect[i].clear();
    prev_effect[i].clear();
  }
  for (int x=1; x<=9; ++x) {
    for (int y=1; y<=9; ++y) {
      const Square sq(x, y);
      for (int i=0; i<Piece::SIZE; ++i) {
	if (effectAt(sq).test(i))
	  each_effect[i].set(sq);
	if (prev.effectAt(sq).test(i))
	  prev_effect[i].set(sq);
      }
      if (! changed_all.test(sq))
      {
	if (effectAt(sq) != prev.effectAt(sq)) {
#ifndef MINIMAL
	  if (show_error)
	    std::cerr << "changedEffects unset\n" << *this << moved << sq << "\n";	  
#endif
	  return false;
	}
      }
      for (int i=0; i<2; ++i) 
      {
	const Player pl = indexToPlayer(i);
	if (! changed_squares[pl].test(sq))
	{
	  if ((effectAt(sq) & piecesOnBoard(pl))
	      != (prev.effectAt(sq) & prev.piecesOnBoard(pl))) {
#ifndef MINIMAL
	    if (show_error)
	      std::cerr << "changedEffects unset for " << pl << "\n" << *this << moved << sq << "\n";
#endif
	    return false;
	  }
	}
      }
    }
  }
  // test changedPieces()
  const NumBitmapEffect changed_effect_pieces = changedPieces(); 
  for (int i=0; i<Piece::SIZE; ++i) {
    if (each_effect[i] == prev_effect[i])
      continue;
    if (! changed_effect_pieces.test(i)) {
#ifndef MINIMAL
      if (show_error)
	std::cerr << "changedPieces() unset\n" << *this << moved << i 
		  << " " << each_effect[i] << " != " <<  prev_effect[i] << "\n";
#endif
      return false;
    }
  }
  // test effectedChanged(Player pl)
  for (int i=0; i<Piece::SIZE; ++i) 
  {
    for (int j=0; j<2; ++j) 
    {
      const Player pl = indexToPlayer(j);
      if (prev.pieceOf(i).square() == moved.to())
	continue;		// captured
      if (prev.effectedMask(pl).test(i) != effectedMask(pl).test(i)) {
	if (! effectedChanged(pl).test(i)) {
#ifndef MINIMAL
	  if (show_error)
	    std::cerr << "effectedChanged(" << pl << ") unset\n" << *this << moved << i 
		      << " " << prev.effectedChanged(pl) << " != " << prev.effectedChanged(WHITE) << "\n";
#endif
	  return false;
	}
      }
    }
  }
  return true;
}

template <bool show_error>
bool
#if (defined __GNUC__) && (! defined GPSONE) && (! defined GPSUSIONE)
__attribute__ ((used,noinline))
#endif
osl::state::NumEffectState::isAlmostValidMove(Move move) const{
  assert(move.isValid());
  assert(move.isNormal());
  assert(this->turn() == move.player());
  assert(isValidMoveByRule(move, true));

  const Square from=move.from();
  if (from.isPieceStand()) // 打つ手
    return isAlmostValidDrop<show_error>(move);
  const Square to=move.to();
  const Piece from_piece = this->pieceAt(from);
    
  if (! testValidityOtherThanEffect<show_error>(move))
    return false;
  if(!hasEffectByPiece(from_piece,to)){
    if (show_error) {
      std::cerr << " No such move2 : " << move << std::endl;
    }
    return false;
  }
  return true;
}

bool osl::state::NumEffectState::
isAlmostValidMove(Move move,bool show_error) const{
#ifdef MINIMAL
  show_error=false;
#endif
  if(show_error)
    return isAlmostValidMove<true>(move);
  else
    return isAlmostValidMove<false>(move);
}

#ifndef MINIMAL
void osl::state::NumEffectState::showEffect(std::ostream& os) const
{
  os<< static_cast<SimpleState const&>(*this);
  for(int y=1;y<=9;y++){
    os << 'P' << y;  
    for(int x=9;x>0;x--){
      Square pos(x,y);
      os << record::csa::show(pieceAt(pos)) << effectAt(pos);
    }
    os << std::endl;
  }
  // 持ち駒の表示
  for(int num=0;num<Piece::SIZE;num++){
    if (standMask(BLACK).test(num)){
      os << "P+00" << record::csa::show(Piece_Table.getPtypeOf(num))
	 << std::endl;
    }
    else if (standMask(WHITE).test(num)){
      os << "P-00" << record::csa::show(Piece_Table.getPtypeOf(num))
	 << std::endl;
    }
  }
}
#endif

osl::container::PieceMask osl::state::NumEffectState::
makePinOpen(osl::Square target,osl::Player defense)
{
  PieceMask pins;
  if(target.isPieceStand()) return pins;
  PieceMask mask=piecesOnBoard(alt(defense));
  makePinOpenDir<UL>(target,pins,mask,defense);
  makePinOpenDir<U>(target,pins,mask,defense);
  makePinOpenDir<UR>(target,pins,mask,defense);
  makePinOpenDir<L>(target,pins,mask,defense);
  makePinOpenDir<R>(target,pins,mask,defense);
  makePinOpenDir<DL>(target,pins,mask,defense);
  makePinOpenDir<D>(target,pins,mask,defense);
  makePinOpenDir<DR>(target,pins,mask,defense);
  return pins;
}

void osl::state::NumEffectState::
makePinOpen(osl::Player defense)
{
  pin_or_open[defense]=makePinOpen(kingSquare(defense),defense);
}

const osl::mask_t osl::state::NumEffectState::
effectBit(Player attack, Ptype ptype, Square target) const
{
  switch (ptype) {
  case PAWN: case PPAWN:
    return effectBit<PAWN>(attack, target);
  case LANCE: case PLANCE:
    return effectBit<LANCE>(attack, target);
  case KNIGHT: case PKNIGHT:
    return effectBit<KNIGHT>(attack, target);
  case SILVER: case PSILVER:
    return effectBit<SILVER>(attack, target);
  case GOLD:
    return effectBit<GOLD>(attack, target);
  case BISHOP: case PBISHOP:
    return effectBit<BISHOP>(attack, target);
  case ROOK: case PROOK:
    return effectBit<ROOK>(attack, target);
  case KING:
    return effectBit<KING>(attack, target);
  default:
    assert(0);
  }
  return mask_t();
}

void osl::state::NumEffectState::copyFrom(const NumEffectState& src)
{
#ifndef MINIMAL
  (*this).used_mask=src.used_mask;
#endif
  (*this).stand_mask=src.stand_mask;
#if defined(i386) || defined(__x86_64)
  {  
    v2di b16=*((v2di*)&src.board[16]);
    v2di b20=*((v2di*)&src.board[20]);
    v2di b24=*((v2di*)&src.board[24]);
    v2di b32=*((v2di*)&src.board[32]);
    v2di b36=*((v2di*)&src.board[36]);
    v2di b40=*((v2di*)&src.board[40]);
    v2di b48=*((v2di*)&src.board[48]);
    v2di b52=*((v2di*)&src.board[52]);
    v2di b56=*((v2di*)&src.board[56]);

    *((v2di*)&(*this).board[16])=b16;
    *((v2di*)&(*this).board[20])=b20;
    *((v2di*)&(*this).board[24])=b24;
    *((v2di*)&(*this).board[32])=b32;
    *((v2di*)&(*this).board[36])=b36;
    *((v2di*)&(*this).board[40])=b40;
    *((v2di*)&(*this).board[48])=b48;
    *((v2di*)&(*this).board[52])=b52;
    *((v2di*)&(*this).board[56])=b56;


    v2di b64=*((v2di*)&src.board[64]);
    v2di b68=*((v2di*)&src.board[68]);
    v2di b72=*((v2di*)&src.board[72]);

    v2di b80=*((v2di*)&src.board[80]);
    v2di b84=*((v2di*)&src.board[84]);
    v2di b88=*((v2di*)&src.board[88]);

    v2di b96=*((v2di*)&src.board[96]);
    v2di b100=*((v2di*)&src.board[100]);
    v2di b104=*((v2di*)&src.board[104]);


    *((v2di*)&(*this).board[64])=b64;
    *((v2di*)&(*this).board[68])=b68;
    *((v2di*)&(*this).board[72])=b72;

    *((v2di*)&(*this).board[80])=b80;
    *((v2di*)&(*this).board[84])=b84;
    *((v2di*)&(*this).board[88])=b88;

    *((v2di*)&(*this).board[96])=b96;
    *((v2di*)&(*this).board[100])=b100;
    *((v2di*)&(*this).board[104])=b104;

    v2di b112=*((v2di*)&src.board[112]);
    v2di b116=*((v2di*)&src.board[116]);
    v2di b120=*((v2di*)&src.board[120]);

    v2di b128=*((v2di*)&src.board[128]);
    v2di b132=*((v2di*)&src.board[132]);
    v2di b136=*((v2di*)&src.board[136]);

    v2di b144=*((v2di*)&src.board[144]);
    v2di b148=*((v2di*)&src.board[148]);
    v2di b152=*((v2di*)&src.board[152]);

    *((v2di*)&(*this).board[112])=b112;
    *((v2di*)&(*this).board[116])=b116;
    *((v2di*)&(*this).board[120])=b120;

    *((v2di*)&(*this).board[128])=b128;
    *((v2di*)&(*this).board[132])=b132;
    *((v2di*)&(*this).board[136])=b136;

    *((v2di*)&(*this).board[144])=b144;
    *((v2di*)&(*this).board[148])=b148;
    *((v2di*)&(*this).board[152])=b152;

    v2di p0=*((v2di*)&src.pieces[0]);
    v2di p4=*((v2di*)&src.pieces[4]);
    v2di p8=*((v2di*)&src.pieces[8]);
    v2di p12=*((v2di*)&src.pieces[12]);
    v2di p16=*((v2di*)&src.pieces[16]);
    v2di p20=*((v2di*)&src.pieces[20]);
    v2di p24=*((v2di*)&src.pieces[24]);
    v2di p28=*((v2di*)&src.pieces[28]);
    v2di p32=*((v2di*)&src.pieces[32]);
    v2di p36=*((v2di*)&src.pieces[36]);
    *((v2di*)&(*this).pieces[0])=p0;
    *((v2di*)&(*this).pieces[4])=p4;
    *((v2di*)&(*this).pieces[8])=p8;
    *((v2di*)&(*this).pieces[12])=p12;
    *((v2di*)&(*this).pieces[16])=p16;
    *((v2di*)&(*this).pieces[20])=p20;
    *((v2di*)&(*this).pieces[24])=p24;
    *((v2di*)&(*this).pieces[28])=p28;
    *((v2di*)&(*this).pieces[32])=p32;
    *((v2di*)&(*this).pieces[36])=p36;
  }
#else
  for(int x=1;x<=9;x++)
    for(int y=1;y<=9;y++)
      (*this).board[Square(x,y).index()]=src.board[Square(x,y).index()];
  (*this).pieces=src.pieces;
#endif
  (*this).pawnMask=src.pawnMask;
  this->stand_count = src.stand_count;
  this->player_to_move=src.player_to_move;
  effects.copyFrom(src.effects);
  this->pieces_onboard=src.pieces_onboard;
  (*this).promoted=src.promoted;
  (*this).pin_or_open=src.pin_or_open;
  (*this).king_mobility=src.king_mobility;
  (*this).king8infos=src.king8infos;
}

namespace osl
{
  // explicit template instantiation

  template bool NumEffectState:: 
  hasEffectByWithRemove<BLACK>(Square, Square) const;
  template bool NumEffectState:: 
  hasEffectByWithRemove<WHITE>(Square, Square) const;
  template void NumEffectState::makeKing8Info<BLACK>();
  template void NumEffectState::makeKing8Info<WHITE>();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
