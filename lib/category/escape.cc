/* escape.cc
 */
#include "osl/category/escape.h"
#include "osl/storeMoveAction.h"
#include "osl/generateEscapeMoves.h"
#include "osl/pieceEval.h"
#include <string>

// const osl::category::PieceValueTable& osl::category::AddSupport::probTable
// (osl::category::Escape::probTable);
const osl::category::PieceValueTable& osl::category::ImmediateEscape::probTable
(osl::category::EscapeCommon::probTable);
const osl::category::PieceValueTable& osl::category::AddEffectToLastEffect::probTable
(osl::category::EscapeCommon::probTable);

struct osl::category::EscapeCommon::Generator
{
  const CategoryEnv::effect_state_t *state;
  StoreMoveAction *out;
  Generator(const CategoryEnv::effect_state_t *s, StoreMoveAction *o)
    : state(s), out(o)
  {
  }
  void operator()(Piece p)
  {
    if (state->hasEffectBy(alt(state->getTurn()),getPosition(p)))
    {
      GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	generateMoves(*state,state->getTurn(), p, *out);
#if 0
      // 成績が落ちるので別のカテゴリに移す予定 8/31
      const Piece attacker =
	state->hasEffectPiece(alt(state->getTurn()),getPosition(p));
      assert(alt(state->getTurn()) == getOwner(attacker));
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	GenerateAddEffectMoves<CategoryEnv::effect_state_t, StoreMoveAction>::
	  generateMoves(state->getTurn(), *state, getPosition(p), *out);
#endif
    }
  }
};

template struct osl::category::Escape<osl::ROOK>;
template struct osl::category::Escape<osl::BISHOP>;
template struct osl::category::Escape<osl::GOLD>;
template struct osl::category::Escape<osl::SILVER>;
template struct osl::category::Escape<osl::KNIGHT>;
template struct osl::category::Escape<osl::LANCE>;
template struct osl::category::Escape<osl::PAWN>;


template <osl::Ptype PTYPE>
void osl::category::Escape<PTYPE>::
generate(const CategoryEnv& env, MoveVector& out)
{
  StoreMoveAction store(out);
  Generator gen(env.state, &store);
  if (env.state->getTurn() == BLACK)
    (*env.state).template forEachOnBoard<BLACK,PTYPE,Generator>(gen);
  else
    (*env.state).template forEachOnBoard<WHITE,PTYPE,Generator>(gen);
}

template <osl::Ptype PTYPE>
const char * osl::category::Escape<PTYPE>::getName()
{
  static std::string name = std::string("Escape-")
    + PtypeTraits<PTYPE>::name();
  return name.c_str(); 
}


struct osl::category::AddSupport::Test
{
  const CategoryEnv::effect_state_t *state;
  PtypeO ptypeo;
  Position supportFrom;
  bool *result;
  Test(const CategoryEnv::effect_state_t *s, Move m, bool *r)
    : state(s), ptypeo(getPtypeO(m)), supportFrom(getTo(m)), result(r)
  {
  }
  void operator()(Piece p)
  {
    const Player opponent = alt(getOwner(p));
    const Position target = getPosition(p);
    if (state->hasEffectBy(opponent, target)
	&& state->hasEffectFromTo(ptypeo, supportFrom, target))
    {
      // 複数の駒の効きがある場合は運次第
      const Piece attacker = state->hasEffectPiece(opponent, target);
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	*result = true;
    }
    
  }
};

template bool osl::category::
AddSupport::isInCategory<osl::BLACK>(const CategoryEnv&, Move);
template bool osl::category::
AddSupport::isInCategory<osl::WHITE>(const CategoryEnv&, Move);

template<osl::Player P>
bool osl::category::
AddSupport::isInCategory(const CategoryEnv& env, Move move)
{
  bool result = false;
  Test t(env.state, move, &result);
  (*env.state).template forEachOnBoard<P,ROOK,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,BISHOP,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,GOLD,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,SILVER,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,KNIGHT,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,LANCE,Test>(t);
  if (result)
    return true;
  (*env.state).template forEachOnBoard<P,PAWN,Test>(t);
  return result;
}

bool osl::category::
AddSupport::isInCategory(const CategoryEnv& env, Move move)
{
  if (getPlayer(move) == BLACK)
    return isInCategory<BLACK>(env, move);
  else
    return isInCategory<WHITE>(env, move);
}


struct osl::category::ImmediateEscape::PositionAction
{
  const CategoryEnv::effect_state_t *state;
  Position attackFrom;
  StoreMoveAction *store;
  PositionAction(const CategoryEnv::effect_state_t *s, Position from,
		 StoreMoveAction *out)
    : state(s), attackFrom(from), store(out)
  {
  }
  template<Player P>
  void doAction(Piece attacker, Position pos)
  {
    const Piece p = state->getPieceAt(pos);
    if (isPiece(p) && (getOwner(p) == state->getTurn()))
    {
      GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	generateMoves(*state, state->getTurn(), p,
		      attackFrom, *store);
#if 0
      // 成績が落ちるので別のカテゴリに移す予定 8/31
      if (ptypeEvalTable.getVal(getPtype(attacker)) 
	  >= ptypeEvalTable.getVal(getPtype(p)))
	GenerateAddEffectMoves<CategoryEnv::effect_state_t, StoreMoveAction>::
	  generateMoves(state->getTurn(), *state, pos, *store);
#endif
    }
  }
};

void osl::category::ImmediateEscape::
generate(const CategoryEnv& env, MoveVector& out)
{
  if (! env.history->hasLastMove()) 
    return;
  const Move lastMove=env.history->lastMove();
  const Position pos = getTo(lastMove);
  const Piece attacker = env.state->getPieceAt(pos);
  assert(isPiece(attacker));
  assert(getOwner(attacker) == alt(env.state->getTurn()));

  StoreMoveAction store(out);
  PositionAction a(env.state, pos, &store);
  env.state->forEachEffectOfPiece(attacker,a);
}

struct osl::category::AddEffectToLastEffect::CheckEffect
{
  bool *result;
  const BitSimpleState& state;
  Move move;
  CheckEffect(bool *r, const BitSimpleState& s, Move m)
    : result(r), state(s), move(m)
  {
  }
  template <Player P>
  void doAction(Piece piece, Position lastAttack)
  {
    if (! isOnBoard(lastAttack))
      return;
    const Piece attacked = state.getPieceAt(lastAttack);
    if (((attacked == PIECE_EMPTY) // 敵の駒を含める場合もあまり変わらないので後で追求
	 || (getOwner(attacked) == state.getTurn()))
	&& state.hasEffectFromTo(getPtypeO(move), getTo(move), lastAttack))
      *result = true;
  }
};
bool osl::category::AddEffectToLastEffect::
isInCategory(const CategoryEnv& env, Move move)
{
  if (! env.history->hasLastMove()) 
    return false;
  const Move lastMove=env.history->lastMove();
  const Position lastTo = getTo(lastMove);
  if (lastTo==getTo(move))
    return false;		// TakeBack は除く
  bool result = false;
  CheckEffect action(&result, *env.state, move);
  env.state->forEachEffectOfPiece(env.state->getPieceAt(lastTo), action);
  return result;
}

const osl::category::PieceValueTable osl::category::EscapeCommon::probTable={{
  1500, // -2750 0/1007
  1500, // -2718 0/1007
  1537, // -2686 1/42613
  1534, // -2654 1/41606
  1534, // -2622 1/41619
  1534, // -2590 1/41619
  1534, // -2558 1/41619
  1553, // -2526 1/47452
  1500, // -2494 0/5846
  1498, // -2462 1/32330
  1498, // -2430 1/32323
  1498, // -2398 1/32323
  1415, // -2366 4/73093
  1332, // -2334 98/1005663
  1330, // -2302 97/979179
  1330, // -2270 97/979919
  1329, // -2238 98/986513
  1328, // -2206 95/945743
  1323, // -2174 105/1013443
  1273, // -2142 11/75040
  1278, // -2110 11/77431
  1281, // -2078 11/79079
  1282, // -2046 10/72479
  1325, // -2014 131/1278407
  1367, // -1982 268/3493132
  1366, // -1950 268/3490741
  1365, // -1918 272/3499432
  1360, // -1886 286/3556616
  1379, // -1854 165/2350688
  1378, // -1822 167/2359163
  1317, // -1790 22/203399
  1340, // -1758 18/194708
  1297, // -1726 30/241904
  1347, // -1694 16/182332
  1386, // -1662 371/5544530
  1375, // -1630 470/6503181
  1373, // -1598 468/6376520
  1361, // -1566 511/6408431
  1354, // -1534 608/7264610
  1287, // -1502 253/1902412
  1271, // -1470 315/2117095
  1235, // -1438 222/1166167
  1262, // -1406 179/1134256
  1234, // -1374 260/1354369
  1154, // -1342 151/450994
  1155, // -1310 171/515917
  1224, // -1278 1051/5115802
  1225, // -1246 1043/5099604
  1207, // -1214 1475/6376919
  1175, // -1182 3770/13044104
  1175, // -1150 3750/12979181
  1170, // -1118 3898/13022348
  1125, // -1086 3507/8594372
  1121, // -1054 3075/7317057
  1120, // -1022 3112/7328912
  953, // -990 919/680455
  969, // -958 771/637288
  963, // -926 916/728573
  987, // -894 365/341981
  1085, // -862 4618/8571447
  1080, // -830 4806/8600373
  1082, // -798 4623/8361532
  1027, // -766 7099/8781511
  1024, // -734 7207/8754016
  747, // -702 2954/524550
  772, // -670 4010/849489
  781, // -638 6511/1466665
  801, // -606 4035/1046686
  787, // -574 5239/1230020
  786, // -542 4986/1166230
  785, // -510 5209/1205425
  784, // -478 6406/1476773
  779, // -446 3680/818816
  769, // -414 4468/923510
  780, // -382 9721/2172995
  781, // -350 9498/2133800
  772, // -318 10375/2196796
  650, // -286 113862/10376783
  650, // -254 113074/10272089
  649, // -222 114080/10302002
  630, // -190 113777/9012490
  630, // -158 112900/8949494
  630, // -126 114958/9091629
  509, // -94 9218/315355
  463, // -62 2684442/66594770
  463, // -30 2691717/66918737
  463, // 2 2685563/66775430
  463, // 34 2685636/66776585
  463, // 66 2683580/66634522
  540, // 98 8356/355107
  484, // 130 22734/651852
  436, // 162 14459/298092
  436, // 194 14386/296937
  437, // 226 14907/308791
  437, // 258 14905/308719
  349, // 290 94706/1064376
  325, // 322 80332/767645
  325, // 354 80326/767525
  325, // 386 80326/767526
  316, // 418 107088/962772
  292, // 450 27287/207115
  292, // 482 27287/207115
  292, // 514 27283/207101
  292, // 546 27283/207100
  292, // 578 27283/207100
  292, // 610
  292, // 642
  292, // 674
  292, // 706
  292, // 738
  292, // 770
  292, // 802
  292, // 834
  292, // 866
  292, // 898
  292, // 930
  292, // 962
  292, // 994
  292, // 1026
  292, // 1058
  292, // 1090
  292, // 1122
  292, // 1154
  292, // 1186
  292, // 1218
  292, // 1250
  292, // 1282
  292, // 1314
  292, // 1346
  292, // 1378
  292, // 1410
  292, // 1442
  292, // 1474
  292, // 1506
  292, // 1538
  292, // 1570
  292, // 1602
  292, // 1634
  292, // 1666
  292, // 1698
  292, // 1730
  292, // 1762
  292, // 1794
  292, // 1826
  292, // 1858
  292, // 1890
  292, // 1922
  292, // 1954
  292, // 1986
  292, // 2018
  292, // 2050
  292, // 2082
  292, // 2114
  292, // 2146
  292, // 2178
  292, // 2210
  292, // 2242
  292, // 2274
  292, // 2306
  292, // 2338
  292, // 2370
  292, // 2402
  292, // 2434
  292, // 2466
  292, // 2498
  292, // 2530
  292, // 2562
  292, // 2594
  292, // 2626
  292, // 2658
  292, // 2690
  292, // 2722
}};

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
