/* capture.cc
 */
#include "osl/category/capture.h"
#include "osl/generateCaptureMoves.h"
#include "osl/storeMoveAction.h"

const osl::category::PieceValueTable& 
osl::category::ContinueCapture::probTable(osl::category::CaptureCommon::probTable);

template <osl::Ptype PTYPE>
void osl::category::Capture<PTYPE>::
generate(const CategoryEnv& env, MoveVector& out)
{
  StoreMoveAction a(out);
  for (int i=PtypeTraits<PTYPE>::indexMin; 
       i<PtypeTraits<PTYPE>::indexLimit; i++)
  {
    const Piece target = env.state->getPieceOf(i);
    if (getOwner(target) == alt(env.state->getTurn()))
    {
      GenerateCaptureMoves<NumEffectState,StoreMoveAction>
	::generateMoves(env.state->getTurn(), *env.state, 
			getPosition(target), a);
    }
  }
}

template <osl::Ptype PTYPE>
const char * osl::category::Capture<PTYPE>::getName()
{
  static std::string name = std::string("Capture-")
    + PtypeTraits<PTYPE>::name();
  return name.c_str(); 
}

template struct osl::category::Capture<osl::ROOK>;
template struct osl::category::Capture<osl::BISHOP>;
template struct osl::category::Capture<osl::GOLD>;
template struct osl::category::Capture<osl::SILVER>;
template struct osl::category::Capture<osl::KNIGHT>;
template struct osl::category::Capture<osl::LANCE>;
template struct osl::category::Capture<osl::PAWN>;


struct osl::category::ContinueCapture::PositionAction
{
  const CategoryEnv::effect_state_t *state;
  Position attackFrom;
  Ptype attackerPtype;
  MoveVector *out;
  PositionAction(const CategoryEnv::effect_state_t *s, 
		 Position from, Ptype ptype,
		 MoveVector *o)
    : state(s), attackFrom(from), attackerPtype(ptype), out(o)
  {
  }
  template<Player P>
  void doAction(Piece, Position pos)
  {
    const Piece target = state->getPieceAt(pos);
    if (isPiece(target) && (getOwner(target) == alt(state->getTurn())))
    {
      if (isBasic(attackerPtype) && canPromote(attackerPtype)
	  && (canPromotePosition(state->getTurn(), pos)
	      || canPromotePosition(state->getTurn(), attackFrom)))
      {
	// promotion move
	const Move m1 = 
	  newMove(attackFrom, pos, promote(attackerPtype),
		  getPtype(target), true, state->getTurn());
	out->push_back(m1);
      }
      if ((! isBasic(attackerPtype))
	  || canDropTo(state->getTurn(), attackerPtype, pos))
      {
	// no promotion move
	const Move m2 = 
	  newMove(attackFrom, pos, attackerPtype,
		  getPtype(target), false, state->getTurn());
	out->push_back(m2);
      }
    }
  }
};
void osl::category::
ContinueCapture::generate(const CategoryEnv& env, MoveVector& out)
{
  if (! isEffective(env))
    return;
  const Move lastLastMove=env.history->lastMove(2);
  const Position attackFrom = getTo(lastLastMove);
  const Piece attacker = env.state->getPieceAt(attackFrom);
  assert(isPiece(attacker));
  if (getOwner(attacker) != env.state->getTurn())
    return;
	
  PositionAction a(env.state, attackFrom, getPtype(attacker), &out);
  env.state->forEachEffectOfPiece(attacker,a);
}

const osl::category::PieceValueTable osl::category::CaptureCommon::probTable={{
  1000, // -2750
  1000, // -2718
  1000, // -2686
  1000, // -2654
  1000, // -2622
  1000, // -2590
  1000, // -2558
  1000, // -2526
  1000, // -2494
  992, // -2462 11/10730
  993, // -2430 11/10733
  993, // -2398 11/10733
  993, // -2366 11/10733
  1007, // -2334 11/11885
  500, // -2302 0/1155
  500, // -2270 0/1155
  500, // -2238 0/1152
  500, // -2206 0/1152
  896, // -2174 20/9968
  878, // -2142 20/8816
  1052, // -2110 716/1057684
  1052, // -2078 716/1058086
  1052, // -2046 716/1058086
  1052, // -2014 718/1061469
  1055, // -1982 706/1058610
  992, // -1950 10/9742
  999, // -1918 10/10207
  927, // -1886 22/13633
  900, // -1854 20/10250
  976, // -1822 1245/1084070
  1031, // -1790 3301/4198529
  1031, // -1758 3301/4198064
  1030, // -1726 3314/4204574
  1031, // -1694 3302/4200746
  1030, // -1662 3334/4216194
  1051, // -1630 2171/3169806
  885, // -1598 107/49390
  855, // -1566 146/54871
  827, // -1534 1466/452942
  825, // -1502 1434/437494
  1022, // -1470 5202/6240562
  1022, // -1438 5208/6240893
  1023, // -1406 5169/6235412
  1018, // -1374 5380/6261492
  1049, // -1342 4047/5856911
  1041, // -1310 4349/5923438
  770, // -1278 942/196698
  759, // -1246 874/168935
  699, // -1214 6306/805052
  707, // -1182 9254/1243546
  703, // -1150 8952/1177019
  661, // -1118 18248/1792382
  681, // -1086 20165/2266163
  678, // -1054 14733/1630046
  684, // -1022 16048/1844271
  704, // -990 23386/3080197
  745, // -958 14090/2464834
  705, // -926 20572/2735337
  690, // -894 18294/2185228
  661, // -862 37669/3681675
  632, // -830 45925/3679040
  580, // -798 35428/1978540
  589, // -766 43670/2592820
  586, // -734 42513/2472073
  539, // -702 23138/975626
  617, // -670 51306/3717562
  637, // -638 43056/3562920
  640, // -606 34814/2948640
  601, // -574 64201/4139634
  608, // -542 58876/3989878
  605, // -510 61007/4049279
  497, // -478 60440/1900915
  496, // -446 59119/1843967
  483, // -414 68883/1961495
  435, // -382 88508/1806817
  433, // -350 86377/1747416
  434, // -318 87553/1781300
  435, // -286 68779/1409156
  445, // -254 59015/1291628
  445, // -222 61300/1341186
  411, // -190 40438/700775
  408, // -158 39262/666891
  374, // -126 58667/788581
  350, // -94 49840/567153
  327, // -62 367412/3547489
  325, // -30 374677/3567877
  319, // 2 346527/3171972
  315, // 34 402615/3593530
  318, // 66 386380/3522020
  297, // 98 68808/541684
  367, // 130 750895/9618247
  368, // 162 759068/9784705
  373, // 194 702980/9363147
  365, // 226 769247/9716808
  365, // 258 766077/9666628
  365, // 290 770249/9689841
  268, // 322 166333/1068636
  248, // 354 148610/832232
  249, // 386 152362/861831
  245, // 418 120299/657392
  244, // 450 116127/634179
  272, // 482 188507/1250415
  272, // 514 145441/963849
  272, // 546 141689/934250
  270, // 578 145516/948899
  285, // 610 164722/1195370
  264, // 642 92342/579134
  264, // 674 97618/610478
  282, // 706 62513/441686
  360, // 738 342375/4180167
  362, // 770 349386/4297340
  372, // 802 295976/3901647
  364, // 834 319298/3994449
  365, // 866 314852/3967619
  271, // 898 34990/229138
  260, // 930 67037/407651
  230, // 962 59997/297430
  248, // 994 36675/204628
  228, // 1026 147166/719672
  228, // 1058 146336/715158
  238, // 1090 323683/1692043
  237, // 1122 359793/1867578
  237, // 1154 355995/1845977
  236, // 1186 363871/1879940
  238, // 1218 276067/1443041
  223, // 1250 98720/466156
  223, // 1282 99531/470078
  185, // 1314 42504/153875
  179, // 1346 34628/119912
  173, // 1378 55494/185292
  171, // 1410 34009/111661
  169, // 1442 33198/107739
  162, // 1474 55934/172076
  158, // 1506 44804/134231
  170, // 1538 80442/262869
  173, // 1570 60747/202817
  173, // 1602 59545/198303
  171, // 1634 66313/218146
  181, // 1666 44169/155507
  165, // 1698 8531/26869
  165, // 1730 9593/30297
  157, // 1762 8513/25384
  166, // 1794 1745/5541
  169, // 1826 48159/155618
  169, // 1858 47567/153920
  171, // 1890 72623/237698
  171, // 1922 71724/234851
  171, // 1954 71633/234436
  170, // 1986 71955/235288
  169, // 2018 28475/92430
  133, // 2050 3419/8652
  134, // 2082 3628/9230
  132, // 2114 3469/8670
  131, // 2146 3147/7818
  132, // 2178 30391/76361
  131, // 2210 29870/74136
  131, // 2242 29661/73558
  131, // 2274 29662/73559
  131, // 2306 29658/73538
  130, // 2338 33093/81689
  117, // 2370 6012/13610
  125, // 2402 3599/8616
  125, // 2434 3599/8616
  125, // 2466 3598/8616
  151, // 2498 163/465
  98, // 2530 1352/2681
  89, // 2562 1189/2217
  89, // 2594 1189/2217
  89, // 2626 1189/2217
  89, // 2658 1189/2216
  91, // 2690 1294/2438
  108, // 2722 105/222
}};

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
