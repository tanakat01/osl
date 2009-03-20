#include "osl/eval/experimental/majorPiece.h"
using osl::container::TripleInt;

template <bool Opening, osl::Ptype MajorBasic>
osl::misc::CArray<int, 18>
osl::eval::experimental::MajorY<Opening, MajorBasic>::table;

template <bool Opening, osl::Ptype MajorBasic>
void osl::eval::experimental::
MajorY<Opening, MajorBasic>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}


template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
RookPawn<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}

template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() && !piece.position().canPromote(piece.owner()) &&
	!state.isPawnMaskSet(piece.owner(), piece.position().x()))
    {
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}


osl::misc::CArray<TripleInt, 180> osl::eval::experimental::RookPawnY::table;
osl::misc::CArray<TripleInt, 1620> osl::eval::experimental::
RookPawnY::y_attack_table;
osl::misc::CArray<TripleInt, 1620> osl::eval::experimental::
RookPawnY::y_defense_table;

void osl::eval::experimental::
RookPawnYX::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    RookPawnY::y_attack_table[i][0] = weights.value(i);
    RookPawnY::y_defense_table[i][0] = weights.value(i + ONE_DIM);
    RookPawnY::y_attack_table[i][1] = weights.value(i + ONE_DIM * 2);
    RookPawnY::y_defense_table[i][1] = weights.value(i + ONE_DIM * 3);
    RookPawnY::y_attack_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2);
    RookPawnY::y_defense_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
  }
}


void osl::eval::experimental::
RookPawnY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    table[i][0] = weights.value(i);
    table[i][1] = weights.value(i + ONE_DIM);
    table[i][2] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

TripleInt osl::eval::experimental::
RookPawnY::eval(const NumEffectState &state,
		const CArray2d<int, 2, 9> &pawns)
{
  TripleInt result;
  const CArray<Position,2> kings = {{
    state.getKingPosition<BLACK>(),
    state.getKingPosition<WHITE>(),
  }};
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
    {
      if (piece.owner() == BLACK)
      {
	const int pawn_y =
	  pawns[PlayerTraits<BLACK>::index][piece.position().x() - 1];
	result +=
	  table[index(piece, pawn_y)] +
	  y_attack_table[indexY(kings[WHITE], piece, pawn_y)] +
	  y_defense_table[indexY(kings[BLACK], piece, pawn_y)];
      }
      else
      {
	int y = pawns[PlayerTraits<WHITE>::index][piece.position().x() - 1];
	if (y != 0)
	  y = 10 - y;
	result -=
	  table[index(piece, y)] +
	  y_attack_table[indexY(kings[BLACK], piece, y)] +
	  y_defense_table[indexY(kings[WHITE], piece, y)];
      }
    }
  }
  return result;
}


TripleInt osl::eval::experimental::AllMajor::weight;

void osl::eval::experimental::
AllMajor::setUp(const Weights &weights,int stage)
{
  weight[stage] = weights.value(0);
}


template <bool Opening>
osl::misc::CArray<int, 32> osl::eval::experimental::MajorGoldSilverAttacked<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::index(
  const NumEffectState &state, Piece piece)
{
  return piece.ptype() + (state.getTurn() == piece.owner() ? 0 : PTYPE_SIZE);
}

template <bool Opening>
template <osl::Ptype PTYPE>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::evalOne(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<PTYPE>::indexMin;
       i < PtypeTraits<PTYPE>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() &&
	state.hasEffectBy(alt(piece.owner()), piece.position()))
    {
      const int weight = table[index(state, piece)];
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  result += evalOne<ROOK>(state);
  result += evalOne<BISHOP>(state);
  result += evalOne<GOLD>(state);
  result += evalOne<SILVER>(state);

  return result;
}

osl::misc::CArray<TripleInt, 612> osl::eval::experimental::RookEffectBase::attack_table;
osl::misc::CArray<TripleInt, 612> osl::eval::experimental::RookEffectBase::defense_table;
osl::misc::CArray<TripleInt, 32> osl::eval::experimental::RookEffectBase::piece_table;

osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::attack_u;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::attack_d;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::attack_r;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::attack_l;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::defense_u;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::defense_d;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::defense_r;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::RookEffectBase::defense_l;
osl::misc::CArray<TripleInt, 722> osl::eval::experimental::RookEffectBase::attack_nospace;
osl::misc::CArray<TripleInt, 722> osl::eval::experimental::RookEffectBase::defense_nospace;


template<osl::Player P>
inline
TripleInt osl::eval::experimental::RookEffectBase::evalOne(
 const NumEffectState& state,
 Position rook,
 Position myKing,
 Position opKing,
 Position up,
 Position dp,
 Position rp,
 Position lp,
 bool isP)
{
  TripleInt result;
  PtypeO uPtypeO=state.getPieceAt(up).ptypeO();
  PtypeO dPtypeO=state.getPieceAt(dp).ptypeO();
  PtypeO rPtypeO=state.getPieceAt(rp).ptypeO();
  PtypeO lPtypeO=state.getPieceAt(lp).ptypeO();
  if(P==WHITE){
    uPtypeO=(PtypeO)(static_cast<int>(uPtypeO)^(~15));
    dPtypeO=(PtypeO)(static_cast<int>(dPtypeO)^(~15));
    rPtypeO=(PtypeO)(static_cast<int>(rPtypeO)^(~15));
    lPtypeO=(PtypeO)(static_cast<int>(lPtypeO)^(~15));
    up=up.rotate180EdgeOK();
    dp=dp.rotate180EdgeOK();
    rp=rp.rotate180EdgeOK();
    lp=lp.rotate180EdgeOK();
    rook=rook.rotate180();
    myKing=myKing.rotate180();
    opKing=opKing.rotate180();
  }
  assert((myKing.y()-dp.y())<(myKing.y()-up.y()));
  assert((myKing.x()-lp.x())<(myKing.x()-rp.x()));
  result+=attack_u[index1(opKing,up,uPtypeO,isP)]+
    attack_d[index1(opKing,dp,dPtypeO,isP)]+
    attack_l[index1(opKing,lp,lPtypeO,isP)]+
    attack_r[index1(opKing,rp,rPtypeO,isP)]+
    defense_u[index1(myKing,up,uPtypeO,isP)]+
    defense_d[index1(myKing,dp,dPtypeO,isP)]+
    defense_l[index1(myKing,lp,lPtypeO,isP)]+
    defense_r[index1(myKing,rp,rPtypeO,isP)]+
    attack_nospace[index2(opKing,rook,isP)]+
    defense_nospace[index2(myKing,rook,isP)];
  return result;
}

TripleInt osl::eval::experimental::
RookEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};
  TripleInt result;
  for (int i = PtypeTraits<ROOK>::indexMin; i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (! p.isOnBoard()) continue;
    const Offset uo=DirectionPlayerTraits<U,BLACK>::offset();
    const Offset d_o=DirectionPlayerTraits<D,BLACK>::offset();
    const Offset lo=DirectionPlayerTraits<L,BLACK>::offset();
    const Offset ro=DirectionPlayerTraits<R,BLACK>::offset();
    const Position pos=p.position();
    Position up,dp,lp,rp;
    for(up=pos+uo;state.getPieceAt(up).isEmpty();up+=uo) ;
    for(dp=pos+d_o;state.getPieceAt(dp).isEmpty();dp+=d_o) ;
    for(lp=pos+lo;state.getPieceAt(lp).isEmpty();lp+=lo) ;
    for(rp=pos+ro;state.getPieceAt(rp).isEmpty();rp+=ro) ;
    const bool isP=p.isPromoted();
    if(p.owner()==BLACK){
      TripleInt result1=evalOne<BLACK>(state,pos,kings[0],kings[1],up,dp,rp,lp,isP);
      result+=result1;
    }
    else{
      result-=evalOne<WHITE>(state,pos,kings[1],kings[0],dp,up,lp,rp,isP);
    }
  }
  return result;
}

void osl::eval::experimental::RookEffect::setUp(const Weights &weights,int stage)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[i][stage] = weights.value(i);
    defense_table[i][stage] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::RookEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    RookEffectBase::piece_table[i][0] = weights.value(i);
    RookEffectBase::piece_table[i][1] = weights.value(i + 32);
    RookEffectBase::piece_table[i][2] = weights.value(i + 32*EndgameIndex);
  }
}

void osl::eval::experimental::
RookEffectPieceKingRelative::setUp(const Weights &weights)
{
  CArray<TripleInt, 19584> piece_attack_table;
  CArray<TripleInt, 19584> piece_defense_table;
  for (size_t i = 0; i < ONE_DIM; ++i)
    {
      piece_attack_table[i][0] = weights.value(i);
      piece_defense_table[i][0] = weights.value(i + ONE_DIM);
      piece_attack_table[i][1] = weights.value(i + ONE_DIM*2);
      piece_defense_table[i][1] = weights.value(i + ONE_DIM*3);
      piece_attack_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2);
      piece_defense_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
    }
  for(int isP=0;isP<2;isP++)
    for(int y_diff=-9;y_diff<=9;y_diff++)
      for(int x_diff= -9;x_diff<=9;x_diff++){
	int i2=index2(x_diff,y_diff,isP);
	if(abs(x_diff)<9 && abs(y_diff)<9){
	  attack_nospace[i2]= 
	    -(attack_table[index(abs(x_diff),y_diff,true,isP)]+
	      attack_table[index(abs(x_diff),y_diff,false,isP)]);
	  defense_nospace[i2]= 
	    -(defense_table[index(abs(x_diff),y_diff,true,isP)]+
	      defense_table[index(abs(x_diff),y_diff,false,isP)]);
	}
	for(int ptypeo= PTYPEO_MIN;ptypeo<=PTYPEO_MAX;ptypeo++){
	  if(getPtype((PtypeO)ptypeo)==(int)PTYPE_EMPTY) continue;
	  int i1=index1(x_diff,y_diff,(PtypeO)ptypeo,isP);
	  int indexPieceH,indexPieceV;
	  int table_ptypeo=ptypeo;
	  if(getPtype((PtypeO)ptypeo)==PTYPE_EDGE) table_ptypeo=PTYPEO_EDGE;
	  if(getPtype((PtypeO)ptypeo)==PTYPE_EDGE || abs(x_diff)==9 || abs(y_diff)==9){
	    indexPieceH= 0+0+(PTYPEO_EDGE-PTYPEO_MIN)*17*9+4896+isP*9792;
	    indexPieceV= 0+0+(PTYPEO_EDGE-PTYPEO_MIN)*17*9+ isP*9792;
	  }
	  else{
	    indexPieceH= index0(abs(x_diff),-y_diff,(PtypeO)ptypeo,true,isP);
	    indexPieceV= index0(abs(x_diff),-y_diff,(PtypeO)ptypeo,false,isP);
	  }
	  attack_u[i1]=piece_attack_table[indexPieceV]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_u[i1]=piece_defense_table[indexPieceV];
	  attack_d[i1]=piece_attack_table[indexPieceV]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_d[i1]=piece_defense_table[indexPieceV];
	  if(abs(x_diff)<=8){
	    for(int y_diff_1=y_diff+1;y_diff_1<=8;y_diff_1++){
	      int i=index(abs(x_diff),y_diff_1,false,isP);
	      attack_u[i1]+=attack_table[i];
	      defense_u[i1]+=defense_table[i];
	    }
	    for(int y_diff_1=std::max(-8,y_diff);y_diff_1<=8;y_diff_1++){
	      int i=index(abs(x_diff),y_diff_1,false,isP);
	      attack_d[i1]-=attack_table[i];
	      defense_d[i1]-=defense_table[i];
	    }
	  }
	  attack_l[i1]=piece_attack_table[indexPieceH]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_l[i1]=piece_defense_table[indexPieceH];
	  attack_r[i1]=piece_attack_table[indexPieceH]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_r[i1]=piece_defense_table[indexPieceH];
	  if(abs(y_diff)<=8){
	    for(int x_diff_1=x_diff+1;x_diff_1<=8;x_diff_1++){
	      int i=index(abs(x_diff_1),y_diff,true,isP);
	      attack_r[i1]+=attack_table[i];
	      defense_r[i1]+=defense_table[i];
	    }
	    for(int x_diff_1=std::max(-8,x_diff);x_diff_1<=8;x_diff_1++){
	      int i=index(abs(x_diff_1),y_diff,true,isP);
	      attack_l[i1]-=attack_table[i];
	      defense_l[i1]-=defense_table[i];
	    }
	  }
	}
      }
}



osl::misc::CArray<TripleInt, 256> osl::eval::experimental::RookPromoteDefense::promote_defense_table;

void osl::eval::experimental::RookPromoteDefense::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    promote_defense_table[i][0] = weights.value(i);
    promote_defense_table[i][1] = weights.value(i + ONE_DIM);
    promote_defense_table[i][2] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

TripleInt osl::eval::experimental::
RookPromoteDefense::eval(const NumEffectState &state)
{
  TripleInt result;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (rook.isOnBoard() && !rook.isPromoted() &&
	!rook.position().canPromote(rook.owner()))
    {
      for (Position pos = Board_Table.nextPosition(rook.owner(),
						   rook.position(), U);
	   pos.isOnBoard();
	   pos = Board_Table.nextPosition(rook.owner(),
					  pos, U))
      {
	const Piece attacked = state.getPieceAt(pos);
	if (!attacked.isEmpty())
	{
	  if (attacked.owner() != rook.owner())
	  {
	    const NumBitmapEffect effect = state.getEffect(pos);
	    if (effect.countEffect(attacked.owner()) == 1)
	    {
	      PieceMask mask = effect & state.getOnBoardMask(attacked.owner());
	      const Piece effect_piece = state.getPieceOf(mask.takeOneBit());
	      const int index = attacked.ptype() * 16 + effect_piece.ptype();
	      if (rook.owner() == BLACK)
	      {
		result += promote_defense_table[index];
	      }
	      else
	      {
		result -= promote_defense_table[index];
	      }
	    }
	  }
	  break;
	}
      }
    }
  }
  return result;
}



osl::misc::CArray<TripleInt, 612> osl::eval::experimental::BishopEffectBase::attack_table;
osl::misc::CArray<TripleInt, 612> osl::eval::experimental::BishopEffectBase::defense_table;
osl::misc::CArray<TripleInt, 32> osl::eval::experimental::BishopEffectBase::piece_table;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::attack_ul;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::attack_ur;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::attack_dl;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::attack_dr;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::defense_ul;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::defense_ur;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::defense_dl;
osl::misc::CArray<TripleInt, 23104> osl::eval::experimental::BishopEffectBase::defense_dr;
osl::misc::CArray<TripleInt, 722> osl::eval::experimental::BishopEffectBase::attack_nospace;
osl::misc::CArray<TripleInt, 722> osl::eval::experimental::BishopEffectBase::defense_nospace;


template<osl::Player P>
inline
TripleInt osl::eval::experimental::BishopEffectBase::evalOne(
 const NumEffectState& state,
 Position bishop,
 Position myKing,
 Position opKing,
 Position ulp,
 Position urp,
 Position dlp,
 Position drp,
 bool isP)
{
  TripleInt result;
  PtypeO ulPtypeO=state.getPieceAt(ulp).ptypeO();
  PtypeO urPtypeO=state.getPieceAt(urp).ptypeO();
  PtypeO dlPtypeO=state.getPieceAt(dlp).ptypeO();
  PtypeO drPtypeO=state.getPieceAt(drp).ptypeO();
  if(P==WHITE){
    ulPtypeO=(PtypeO)(static_cast<int>(ulPtypeO)^(~15));
    urPtypeO=(PtypeO)(static_cast<int>(urPtypeO)^(~15));
    dlPtypeO=(PtypeO)(static_cast<int>(dlPtypeO)^(~15));
    drPtypeO=(PtypeO)(static_cast<int>(drPtypeO)^(~15));
    ulp=ulp.rotate180EdgeOK();
    urp=urp.rotate180EdgeOK();
    dlp=dlp.rotate180EdgeOK();
    drp=drp.rotate180EdgeOK();
    bishop=bishop.rotate180();
    myKing=myKing.rotate180();
    opKing=opKing.rotate180();
  }
  result+=attack_ul[index1(opKing,ulp,ulPtypeO,isP)]+
    attack_ur[index1(opKing,urp,urPtypeO,isP)]+
    attack_dl[index1(opKing,dlp,dlPtypeO,isP)]+
    attack_dr[index1(opKing,drp,drPtypeO,isP)]+
    defense_ul[index1(myKing,ulp,ulPtypeO,isP)]+
    defense_ur[index1(myKing,urp,urPtypeO,isP)]+
    defense_dl[index1(myKing,dlp,dlPtypeO,isP)]+
    defense_dr[index1(myKing,drp,drPtypeO,isP)]+
    attack_nospace[index2(opKing,bishop,isP)]+
    defense_nospace[index2(myKing,bishop,isP)];
  return result;
}

TripleInt osl::eval::experimental::
BishopEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};

  TripleInt result;
  for (int i = PtypeTraits<BISHOP>::indexMin; i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
    {
      const Piece p = state.getPieceOf(i);
      if (! p.isOnBoard()) continue;
      const Offset ulo=DirectionPlayerTraits<UL,BLACK>::offset();
      const Offset uro=DirectionPlayerTraits<UR,BLACK>::offset();
      const Offset dlo=DirectionPlayerTraits<DL,BLACK>::offset();
      const Offset dro=DirectionPlayerTraits<DR,BLACK>::offset();
      const Position pos=p.position();
      Position ulp,urp,dlp,drp;
      for(ulp=pos+ulo;state.getPieceAt(ulp).isEmpty();ulp+=ulo) ;
      for(urp=pos+uro;state.getPieceAt(urp).isEmpty();urp+=uro) ;
      for(dlp=pos+dlo;state.getPieceAt(dlp).isEmpty();dlp+=dlo) ;
      for(drp=pos+dro;state.getPieceAt(drp).isEmpty();drp+=dro) ;
      const bool isP=p.isPromoted();
      if(p.owner()==BLACK){
	TripleInt result1=evalOne<BLACK>(state,pos,kings[0],kings[1],ulp,urp,dlp,drp,isP);
	result+=result1;
      }
      else{
	TripleInt result1=evalOne<WHITE>(state,pos,kings[1],kings[0],drp,dlp,urp,ulp,isP);
	result-=result1;
      }
    }
  return result;
}

void osl::eval::experimental::BishopEffect::setUp(const Weights &weights,int stage)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[i][stage] = weights.value(i);
    defense_table[i][stage] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::BishopEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    BishopEffectBase::piece_table[i][0] = weights.value(i);
    BishopEffectBase::piece_table[i][1] = weights.value(i + 32);
    BishopEffectBase::piece_table[i][2] = weights.value(i + 32*EndgameIndex);
  }
}


void osl::eval::experimental::
BishopEffectPieceKingRelative::setUp(const Weights &weights)
{
  CArray<TripleInt, 19584> piece_attack_table;
  CArray<TripleInt, 19584> piece_defense_table;
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    piece_attack_table[i][0] = weights.value(i);
    piece_defense_table[i][0] = weights.value(i + ONE_DIM);
    piece_attack_table[i][1] = weights.value(i + ONE_DIM * 2);
    piece_defense_table[i][1] = weights.value(i + ONE_DIM * 3);
    piece_attack_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2);
    piece_defense_table[i][2] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
  }
  for(int isP=0;isP<2;isP++)
    for(int y_diff=-9;y_diff<=9;y_diff++)
      for(int x_diff= -9;x_diff<=9;x_diff++){
	int i2=index2(x_diff,y_diff,isP);
	if(abs(x_diff)<9 && abs(y_diff)<9){
	  attack_nospace[i2]= 
	    -(attack_table[index(x_diff,y_diff,true,isP)]+
	      attack_table[index(x_diff,y_diff,false,isP)]);
	  defense_nospace[i2]= 
	    -(defense_table[index(x_diff,y_diff,true,isP)]+
	      defense_table[index(x_diff,y_diff,false,isP)]);
	}
	for(int ptypeo= PTYPEO_MIN;ptypeo<=PTYPEO_MAX;ptypeo++){
	  if(getPtype((PtypeO)ptypeo)==(int)PTYPE_EMPTY) continue;
	  int i1=index1(x_diff,y_diff,(PtypeO)ptypeo,isP);
	  int indexPieceUR,indexPieceUL;
	  int table_ptypeo=ptypeo;
	  if(getPtype((PtypeO)ptypeo)==PTYPE_EDGE) table_ptypeo=PTYPEO_EDGE;
	  if(getPtype((PtypeO)ptypeo)==PTYPE_EDGE || abs(x_diff)==9 || abs(y_diff)==9){
	    indexPieceUR= 0+0+(PTYPEO_EDGE-PTYPEO_MIN)*17*9+4896+isP*9792;
	    indexPieceUL= 0+0+(PTYPEO_EDGE-PTYPEO_MIN)*17*9+ isP*9792;
	  }
	  else{
	    indexPieceUR= index0(x_diff,y_diff,(PtypeO)ptypeo,true,isP);
	    indexPieceUL= index0(x_diff,y_diff,(PtypeO)ptypeo,false,isP);
	  }
	  attack_ul[i1]=piece_attack_table[indexPieceUL]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_ul[i1]=piece_defense_table[indexPieceUL];
	  attack_dr[i1]=piece_attack_table[indexPieceUL]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_dr[i1]=piece_defense_table[indexPieceUL];
	  {
	    int y_diff_1=y_diff+1, x_diff_1=x_diff-1;
	    for(;y_diff_1<=8 && x_diff_1>=-8;y_diff_1++,x_diff_1--){
	      if(std::abs(x_diff_1)<=8 && std::abs(y_diff_1)<=8){
		int i=index(x_diff_1,y_diff_1,false,isP);
		attack_ul[i1]+=attack_table[i];
		defense_ul[i1]+=defense_table[i];
	      }
	    }
	  }
	  {
	    int y_diff_1=y_diff, x_diff_1=x_diff;
	    for(;y_diff_1<=8 && x_diff_1>=-8;y_diff_1++,x_diff_1--){
	      if(std::abs(x_diff_1)<=8 && std::abs(y_diff_1)<=8){
		int i=index(x_diff_1,y_diff_1,false,isP);
		attack_dr[i1]-=attack_table[i];
		defense_dr[i1]-=defense_table[i];
	      }
	    }
	  }
	  attack_ur[i1]=piece_attack_table[indexPieceUR]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_ur[i1]=piece_defense_table[indexPieceUR];
	  attack_dl[i1]=piece_attack_table[indexPieceUR]+piece_table[table_ptypeo-PTYPEO_MIN];
	  defense_dl[i1]=piece_defense_table[indexPieceUR];
	  {
	    int y_diff_1=y_diff+1, x_diff_1=x_diff+1;
	    for(;y_diff_1<=8 && x_diff_1<=8;y_diff_1++,x_diff_1++){
	      if(std::abs(x_diff_1)<=8 && std::abs(y_diff_1)<=8){
		int i=index(x_diff_1,y_diff_1,true,isP);
		attack_ur[i1]+=attack_table[i];
		defense_ur[i1]+=defense_table[i];
	      }
	    }
	  }
	  {
	    int y_diff_1=y_diff, x_diff_1=x_diff;
	    for(;y_diff_1<=8 && x_diff_1<=8;y_diff_1++,x_diff_1++){
	      if(std::abs(x_diff_1)<=8 && std::abs(y_diff_1)<=8){
		int i=index(x_diff_1,y_diff_1,true,isP);
		attack_dl[i1]-=attack_table[i];
		defense_dl[i1]-=defense_table[i];
	      }
	    }
	  }
	}
      }
}

osl::misc::CArray<TripleInt, 32> osl::eval::experimental::BishopHead::table;
osl::misc::CArray<TripleInt, 4896> osl::eval::experimental::BishopHead::king_table;


void osl::eval::experimental::BishopHead::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[i][0] = weights.value(i);
    table[i][1] = weights.value(i + ONE_DIM);
    table[i][2] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::
BishopHeadKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    BishopHead::king_table[i][0] = weights.value(i);
    BishopHead::king_table[i][1] = weights.value(i + ONE_DIM);
    BishopHead::king_table[i][2] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

TripleInt osl::eval::experimental::
BishopHead::eval(const NumEffectState &state)
{
  TripleInt result;
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoard() && !p.isPromoted())
    {
      const Position up = Board_Table.nextPosition(p.owner(), p.position(), U);
      if (up.isOnBoard() && !state.hasEffectBy(p.owner(), up))
      {
	const Position king = state.getKingPosition(p.owner());
	const PtypeO ptypeo = state.getPieceAt(up).ptypeO();
	const int idx = index(p.owner(), ptypeo);
	const int index_k = indexK(p.owner(), ptypeo,
				   std::abs(p.position().x() - king.x()),
				   p.position().y() - king.y());
	if (p.owner() == BLACK)
	{
	  result += table[idx] + king_table[index_k];
	}
	else
	{
	  result -= table[idx] + king_table[index_k];
	}
      }
    }
  }
  return result;
}


osl::misc::CArray<TripleInt, 374544> osl::eval::experimental::KingRookBishop::table;

void osl::eval::experimental::KingRookBishop::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[i][0] = weights.value(i);
    table[i][1] = weights.value(i + ONE_DIM);
    table[i][2] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

TripleInt osl::eval::experimental::
KingRookBishop::eval(const NumEffectState &state)
{
  TripleInt result;
  const CArray<Position,2> kings = {{
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (!rook.isOnBoard())
    {
      continue;
    }
    for (int j = PtypeTraits<BISHOP>::indexMin;
	 j < PtypeTraits<BISHOP>::indexLimit;
	 ++j)
    {
      const Piece bishop = state.getPieceOf(j);
      if (!bishop.isOnBoard())
      {
	continue;
      }
      result += table[index<BLACK>(kings[BLACK], rook, bishop)];
      result -= table[index<WHITE>(kings[WHITE], rook, bishop)];
    }
  }
  return result;
}


namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class MajorY<true, ROOK>;
      template class MajorY<false, ROOK>;
      template class MajorY<true, BISHOP>;
      template class MajorY<false, BISHOP>;
      template class RookPawn<true>;
      template class RookPawn<false>;
      template class MajorGoldSilverAttacked<false>;
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
