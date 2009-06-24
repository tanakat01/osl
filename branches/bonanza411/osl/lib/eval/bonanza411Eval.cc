#include "osl/eval/bonanza411Eval.h"
#include "osl/oslConfig.h"
#include <fstream>
#include <iostream>

const int osl::Bonanza411Eval::p_value[32]={
  0,  0,-530,-482,-500,-489,-832,-955,
  -15000,-447, -87,-235,-254,-371,-571,-647,
  0,  0,530,482,500,489,832,955,
  15000,447, 87,235,254,371,571,647,
};

bool osl::eval::Bonanza411Eval::setUp()
{
  std::string filename = OslConfig::home();
  filename += "/data/bonanza411/fv.bin";
  return setUp(filename.c_str());
}
short osl::eval::Bonanza411Eval::pc_on_sq[nsquare][fe_end*(fe_end+1)/2];
short osl::eval::Bonanza411Eval::kkp[nsquare][nsquare][kkp_end];

bool osl::eval::Bonanza411Eval::setUp(const char *filename)
{
  std::ifstream is(filename);
  if(!is)
    return false;
  is.read(reinterpret_cast<char*>(pc_on_sq), (size_t)(pc_on_sq_size*sizeof(short)));
  is.read(reinterpret_cast<char*>(kkp), (size_t)(kkp_size*sizeof(short)));
  if(is.fail())
    return false;
  initializationFlag()=true;
  return true;
}

osl::Bonanza411Eval::Bonanza411Eval(const NumEffectState& state)
{
  material=0;
  for (int num=0;num<Piece::SIZE;num++) {
    Piece p=state.getPieceOf(num);
    material+=p_value[ptypeOIndex(p.ptypeO())];
  }
  recalc_fv(state);
}

void osl::Bonanza411Eval::update_simple(NumEffectState const& state,Move last_move)
{
  if(last_move.ptype()==KING){
    recalc_fv(state);
    return;
  }
  int sq_bk0 = makeSquare(state.getKingPosition<BLACK>());
  int sq_wk0 = makeSquare(state.getKingPosition<WHITE>());
  int sq_bk1 = Inv(sq_wk0);
  int sq_wk1 = Inv(sq_bk0);
  PtypeO ptypeO=last_move.ptypeO();
  Position to=last_move.to();
  Piece p=state.getPieceAt(to);
  int num=p.number();
  int sq=makeSquare(to);
  int score_diff=0;
  const int num14=num+14;
  const int num14_index=num14*(num14+1)/2;
  score_diff= -pieceVal[num14];
  switch(ptypeO){
  case NEW_PTYPEO(BLACK,PAWN):{
    list0[num14]=f_pawn+sq;
    list1[num14]=e_pawn+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_pawn+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,LANCE):{
    list0[num14]=f_lance+sq;
    list1[num14]=e_lance+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_lance+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,KNIGHT):{
    list0[num14]=f_knight+sq;
    list1[num14]=e_knight+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_knight+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,SILVER):{
    list0[num14]=f_silver+sq;
    list1[num14]=e_silver+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_silver+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,GOLD):
  case NEW_PTYPEO(BLACK,PPAWN):
  case NEW_PTYPEO(BLACK,PLANCE):
  case NEW_PTYPEO(BLACK,PKNIGHT):
  case NEW_PTYPEO(BLACK,PSILVER):{
    list0[num14]=f_gold+sq;
    list1[num14]=e_gold+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_gold+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,BISHOP):{
    list0[num14]=f_bishop+sq;
    list1[num14]=e_bishop+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_bishop+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,PBISHOP):{
    list0[num14]=f_horse+sq;
    list1[num14]=e_horse+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_horse+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,ROOK):{
    list0[num14]=f_rook+sq;
    list1[num14]=e_rook+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_rook+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,PROOK):{
    list0[num14]=f_dragon+sq;
    list1[num14]=e_dragon+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_dragon+sq];
    break;
  }
  case NEW_PTYPEO(WHITE,PAWN):{
    list0[num14]=e_pawn+sq;
    list1[num14]=f_pawn+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_pawn+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,LANCE):{
    list0[num14]=e_lance+sq;
    list1[num14]=f_lance+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_lance+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,KNIGHT):{
    list0[num14]=e_knight+sq;
    list1[num14]=f_knight+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_knight+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,SILVER):{
    list0[num14]=e_silver+sq;
    list1[num14]=f_silver+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_silver+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,GOLD):
  case NEW_PTYPEO(WHITE,PPAWN):
  case NEW_PTYPEO(WHITE,PLANCE):
  case NEW_PTYPEO(WHITE,PKNIGHT):
  case NEW_PTYPEO(WHITE,PSILVER):{
    list0[num14]=e_gold+sq;
    list1[num14]=f_gold+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_gold+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,BISHOP):{
    list0[num14]=e_bishop+sq;
    list1[num14]=f_bishop+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_bishop+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,PBISHOP):{
    list0[num14]=e_horse+sq;
    list1[num14]=f_horse+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_horse+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,ROOK):{
    list0[num14]=e_rook+sq;
    list1[num14]=f_rook+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_rook+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,PROOK):{
    list0[num14]=e_dragon+sq;
    list1[num14]=f_dragon+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_dragon+Inv(sq)];
    break;
  }
  default: assert(0);
  }
  score_diff+= pieceVal[num14];

  int sq_bk = sq_bk0;
  int sq_wk = sq_bk1;
  int k0 = list0[num14];
  int k1 = list1[num14];
  score_diff -= piecePieceVal[num14_index+num14];
  score_diff += (piecePieceVal[num14_index+num14]=
		 PcPcOnSq( sq_bk, k0, k0 )-PcPcOnSq( sq_wk, k1, k1 ));
  for ( int i = 0; i < num14; i++ )
  {
    if(!valid[i]) continue;
    int l0 = list0[i];
    int l1 = list1[i];
    score_diff -= piecePieceVal[num14_index+i];
    score_diff += (piecePieceVal[num14_index+i]=
		   PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
  }
  int i_index=num14_index;
  for ( int i = num14+1; i < 54; i++ ){
    i_index+=i;
    if(!valid[i]) continue;
    int l0 = list0[i];
    int l1 = list1[i];
    score_diff -= piecePieceVal[i_index+num14];
    score_diff += (piecePieceVal[i_index+num14]=
		   PcPcOnSq( sq_bk, l0, k0 )-PcPcOnSq( sq_wk, l1, k1 ));
  }
  fv_val=fv_val+score_diff;
}

void osl::Bonanza411Eval::update_capture(NumEffectState const& state,Move last_move)
{
  if(last_move.ptype()==KING){
    recalc_fv(state);
    return;
  }
  int sq_bk0 = makeSquare(state.getKingPosition<BLACK>());
  int sq_wk0 = makeSquare(state.getKingPosition<WHITE>());
  int sq_bk1 = Inv(sq_wk0);
  int sq_wk1 = Inv(sq_bk0);
  int score_diff=0;

  Ptype standPtype=unpromote(last_move.capturePtype());
  int capture_num14=-1;
  for(int i=Ptype_Table.getIndexMin(standPtype);i<Ptype_Table.getIndexLimit(standPtype);i++){
    if(!state.getPieceOf(i).isOnBoard() && valid[i+14]){
      capture_num14=i+14;
      valid[i+14]=false;
      break;
    }
  }
  assert(capture_num14>=0);
  PtypeO standPtypeO=newPtypeO(last_move.player(),standPtype);
  int stand_i=-1;

  switch(standPtypeO){
  case NEW_PTYPEO(BLACK,PAWN):{
    stand_i=0; score_diff= -pieceVal[stand_i];
    list0[ 0] = f_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
    list1[ 0] = e_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
    score_diff+=(pieceVal[0]=kkp[sq_bk0][sq_wk0][ kkp_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,LANCE):{
    stand_i=2; score_diff= -pieceVal[stand_i];
    list0[ 2] = f_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
    list1[ 2] = e_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
    score_diff+=(pieceVal[2] = kkp[sq_bk0][sq_wk0][ kkp_hand_lance  + state.countPiecesOnStand(BLACK,LANCE) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,KNIGHT):{
    stand_i=4; score_diff= -pieceVal[stand_i];
    list0[ 4] = f_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
    list1[ 4] = e_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
    score_diff+=(pieceVal[4] =kkp[sq_bk0][sq_wk0][ kkp_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,SILVER):{
    stand_i=6; score_diff= -pieceVal[stand_i];
    list0[ 6] = f_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
    list1[ 6] = e_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
    score_diff+=(pieceVal[6] = kkp[sq_bk0][sq_wk0][ kkp_hand_silver + state.countPiecesOnStand(BLACK,SILVER) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,GOLD):{
    stand_i=8; score_diff= -pieceVal[stand_i];
    list0[ 8] = f_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
    list1[ 8] = e_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
    score_diff+=(pieceVal[8] = kkp[sq_bk0][sq_wk0][ kkp_hand_gold   + state.countPiecesOnStand(BLACK,GOLD) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,BISHOP):{
    stand_i=10; score_diff= -pieceVal[stand_i];
    list0[10] = f_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
    list1[10] = e_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
    score_diff+=(pieceVal[10] = kkp[sq_bk0][sq_wk0][ kkp_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP) ]);
    break;
  }
  case NEW_PTYPEO(BLACK,ROOK):{
    stand_i=12; score_diff= -pieceVal[stand_i];
    list0[12] = f_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
    list1[12] = e_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
    score_diff+=(pieceVal[12] = kkp[sq_bk0][sq_wk0][ kkp_hand_rook   + state.countPiecesOnStand(BLACK,ROOK) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,PAWN):{
    stand_i=1; score_diff= -pieceVal[stand_i];
    list0[ 1] = e_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
    list1[ 1] = f_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
    score_diff+=(pieceVal[1] = -kkp[sq_bk1][sq_wk1][ kkp_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,LANCE):{
    stand_i=3; score_diff= -pieceVal[stand_i];
    list0[ 3] = e_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
    list1[ 3] = f_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
    score_diff+=(pieceVal[3] = -kkp[sq_bk1][sq_wk1][ kkp_hand_lance  + state.countPiecesOnStand(WHITE,LANCE) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,KNIGHT):{
    stand_i=5; score_diff= -pieceVal[stand_i];
    list0[ 5] = e_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
    list1[ 5] = f_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
    score_diff+=(pieceVal[5] = -kkp[sq_bk1][sq_wk1][ kkp_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,SILVER):{
    stand_i=7; score_diff= -pieceVal[stand_i];
    list0[ 7] = e_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
    list1[ 7] = f_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
    score_diff+=(pieceVal[7] = -kkp[sq_bk1][sq_wk1][ kkp_hand_silver + state.countPiecesOnStand(WHITE,SILVER) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,GOLD):{
    stand_i=9; score_diff= -pieceVal[stand_i];
    list0[ 9] = e_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
    list1[ 9] = f_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
    score_diff+=(pieceVal[9] = -kkp[sq_bk1][sq_wk1][ kkp_hand_gold   + state.countPiecesOnStand(WHITE,GOLD) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,BISHOP):{
    stand_i=11; score_diff= -pieceVal[stand_i];
    list0[11] = e_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
    list1[11] = f_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
    score_diff+=(pieceVal[11] = -kkp[sq_bk1][sq_wk1][ kkp_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP) ]);
    break;
  }
  case NEW_PTYPEO(WHITE,ROOK):{
    stand_i=13; score_diff= -pieceVal[stand_i];
    list0[13] = e_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
    list1[13] = f_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
    score_diff+=(pieceVal[13] = -kkp[sq_bk1][sq_wk1][ kkp_hand_rook   + state.countPiecesOnStand(WHITE,ROOK) ]);
    break;
  }
  default: assert(0);
  }
  score_diff -=pieceVal[capture_num14];

  PtypeO ptypeO=last_move.ptypeO();
  Position to=last_move.to();
  Piece p=state.getPieceAt(to);
  int num=p.number();
  int sq=makeSquare(to);
  const int num14=num+14;
  const int num14_index=num14*(num14+1)/2;
  score_diff-= pieceVal[num14];
  switch(ptypeO){
  case NEW_PTYPEO(BLACK,PAWN):{
    list0[num14]=f_pawn+sq;
    list1[num14]=e_pawn+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_pawn+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,LANCE):{
    list0[num14]=f_lance+sq;
    list1[num14]=e_lance+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_lance+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,KNIGHT):{
    list0[num14]=f_knight+sq;
    list1[num14]=e_knight+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_knight+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,SILVER):{
    list0[num14]=f_silver+sq;
    list1[num14]=e_silver+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_silver+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,GOLD):
  case NEW_PTYPEO(BLACK,PPAWN):
  case NEW_PTYPEO(BLACK,PLANCE):
  case NEW_PTYPEO(BLACK,PKNIGHT):
  case NEW_PTYPEO(BLACK,PSILVER):{
    list0[num14]=f_gold+sq;
    list1[num14]=e_gold+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_gold+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,BISHOP):{
    list0[num14]=f_bishop+sq;
    list1[num14]=e_bishop+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_bishop+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,PBISHOP):{
    list0[num14]=f_horse+sq;
    list1[num14]=e_horse+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_horse+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,ROOK):{
    list0[num14]=f_rook+sq;
    list1[num14]=e_rook+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_rook+sq];
    break;
  }
  case NEW_PTYPEO(BLACK,PROOK):{
    list0[num14]=f_dragon+sq;
    list1[num14]=e_dragon+Inv(sq);
    pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_dragon+sq];
    break;
  }
  case NEW_PTYPEO(WHITE,PAWN):{
    list0[num14]=e_pawn+sq;
    list1[num14]=f_pawn+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_pawn+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,LANCE):{
    list0[num14]=e_lance+sq;
    list1[num14]=f_lance+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_lance+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,KNIGHT):{
    list0[num14]=e_knight+sq;
    list1[num14]=f_knight+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_knight+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,SILVER):{
    list0[num14]=e_silver+sq;
    list1[num14]=f_silver+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_silver+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,GOLD):
  case NEW_PTYPEO(WHITE,PPAWN):
  case NEW_PTYPEO(WHITE,PLANCE):
  case NEW_PTYPEO(WHITE,PKNIGHT):
  case NEW_PTYPEO(WHITE,PSILVER):{
    list0[num14]=e_gold+sq;
    list1[num14]=f_gold+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_gold+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,BISHOP):{
    list0[num14]=e_bishop+sq;
    list1[num14]=f_bishop+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_bishop+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,PBISHOP):{
    list0[num14]=e_horse+sq;
    list1[num14]=f_horse+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_horse+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,ROOK):{
    list0[num14]=e_rook+sq;
    list1[num14]=f_rook+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_rook+Inv(sq)];
    break;
  }
  case NEW_PTYPEO(WHITE,PROOK):{
    list0[num14]=e_dragon+sq;
    list1[num14]=f_dragon+Inv(sq);
    pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_dragon+Inv(sq)];
    break;
  }
  default: assert(0);
  }
  score_diff+= pieceVal[num14];

  int sq_bk = sq_bk0;
  int sq_wk = sq_bk1;
  int stand_index=stand_i*(stand_i+1)/2;
  int capture_index=capture_num14*(capture_num14+1)/2;
  if(num14<capture_num14){
    int j0 = list0[stand_i];
    int j1 = list1[stand_i];
    int k0 = list0[num14];
    int k1 = list1[num14];
    score_diff -= piecePieceVal[stand_index+stand_i];
    score_diff += (piecePieceVal[stand_index+stand_i]=
		   PcPcOnSq( sq_bk, j0, j0 )-PcPcOnSq( sq_wk, j1, j1 ));
    score_diff -= piecePieceVal[num14_index+num14];
    score_diff += (piecePieceVal[num14_index+num14]=
		   PcPcOnSq( sq_bk, k0, k0 )-PcPcOnSq( sq_wk, k1, k1 ));
    score_diff -= piecePieceVal[num14_index+stand_i];
    score_diff += (piecePieceVal[num14_index+stand_i]=
		   PcPcOnSq( sq_bk, k0, j0 )-PcPcOnSq( sq_wk, k1, j1 ));

    score_diff -= piecePieceVal[capture_index+stand_i];
    score_diff -= piecePieceVal[capture_index+num14];
    score_diff -= piecePieceVal[capture_index+capture_num14];
    for ( int i = 0; i < stand_i; i++ )
    {
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[stand_index+i];
      score_diff += (piecePieceVal[stand_index+i]=
		     PcPcOnSq( sq_bk, j0, l0 )-PcPcOnSq( sq_wk, j1, l1 ));
      score_diff -= piecePieceVal[num14_index+i];
      score_diff += (piecePieceVal[num14_index+i]=
		     PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
      score_diff -= piecePieceVal[capture_index+i];
    }
    int i_index=stand_index;
    for ( int i = stand_i+1; i < num14; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[num14_index+i];
      score_diff += (piecePieceVal[num14_index+i]=
		     PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
      score_diff -= piecePieceVal[capture_index+i];
    }

    i_index=num14_index;
    for ( int i = num14+1; i < capture_num14; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[i_index+num14];
      score_diff += (piecePieceVal[i_index+num14]=
		     PcPcOnSq( sq_bk, l0, k0 )-PcPcOnSq( sq_wk, l1, k1 ));
      score_diff -= piecePieceVal[capture_index+i];
    }
    i_index=capture_index;
    for ( int i = capture_num14+1; i < 54; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[i_index+num14];
      score_diff += (piecePieceVal[i_index+num14]=
		     PcPcOnSq( sq_bk, l0, k0 )-PcPcOnSq( sq_wk, l1, k1 ));
      score_diff -= piecePieceVal[i_index+capture_num14];
    }
  }
  else{
    int j0 = list0[stand_i];
    int j1 = list1[stand_i];
    int k0 = list0[num14];
    int k1 = list1[num14];
    score_diff -= piecePieceVal[stand_index+stand_i];
    score_diff += (piecePieceVal[stand_index+stand_i]=
		   PcPcOnSq( sq_bk, j0, j0 )-PcPcOnSq( sq_wk, j1, j1 ));
    score_diff -= piecePieceVal[num14_index+num14];
    score_diff += (piecePieceVal[num14_index+num14]=
		   PcPcOnSq( sq_bk, k0, k0 )-PcPcOnSq( sq_wk, k1, k1 ));
    score_diff -= piecePieceVal[num14_index+stand_i];
    score_diff += (piecePieceVal[num14_index+stand_i]=
		   PcPcOnSq( sq_bk, k0, j0 )-PcPcOnSq( sq_wk, k1, j1 ));

    score_diff -= piecePieceVal[capture_index+stand_i];
    score_diff -= piecePieceVal[capture_index+capture_num14];
    score_diff -= piecePieceVal[num14_index+capture_num14];
    for ( int i = 0; i < stand_i; i++ )
    {
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[stand_index+i];
      score_diff += (piecePieceVal[stand_index+i]=
		     PcPcOnSq( sq_bk, j0, l0 )-PcPcOnSq( sq_wk, j1, l1 ));
      score_diff -= piecePieceVal[num14_index+i];
      score_diff += (piecePieceVal[num14_index+i]=
		     PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
      score_diff -= piecePieceVal[capture_index+i];
    }
    int i_index=stand_index;
    for ( int i = stand_i+1; i < capture_num14; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[num14_index+i];
      score_diff += (piecePieceVal[num14_index+i]=
		     PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
      score_diff -= piecePieceVal[capture_index+i];
    }

    i_index=capture_index;
    for ( int i = capture_num14+1; i < num14; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[num14_index+i];
      score_diff += (piecePieceVal[num14_index+i]=
		     PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
      score_diff -= piecePieceVal[i_index+capture_num14];
    }
    i_index=num14_index;
    for ( int i = num14+1; i < 54; i++ )
    {
      i_index+=i;
      if(!valid[i]) continue;
      int l0 = list0[i];
      int l1 = list1[i];
      score_diff -= piecePieceVal[i_index+stand_i];
      score_diff += (piecePieceVal[i_index+stand_i]=
		     PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
      score_diff -= piecePieceVal[i_index+num14];
      score_diff += (piecePieceVal[i_index+num14]=
		     PcPcOnSq( sq_bk, l0, k0 )-PcPcOnSq( sq_wk, l1, k1 ));
      score_diff -= piecePieceVal[i_index+capture_num14];
    }
  }
  fv_val=fv_val+score_diff;
}

void osl::Bonanza411Eval::update_drop(NumEffectState const& state,Move last_move)
{
  int sq_bk0 = makeSquare(state.getKingPosition<BLACK>());
  int sq_wk0 = makeSquare(state.getKingPosition<WHITE>());
  int sq_bk1 = Inv(sq_wk0);
  int sq_wk1 = Inv(sq_bk0);
  PtypeO ptypeO=last_move.ptypeO();
  Position to=last_move.to();
  Piece p=state.getPieceAt(to);
  int num=p.number();
  int sq=makeSquare(to);
  int score_diff=0;
  int stand_i=-1;
  const int num14=num+14;
  const int num14_index=num14*(num14+1)/2;
  valid[num14]=true;
  switch(ptypeO){
  case NEW_PTYPEO(BLACK,PAWN):{
    stand_i=0; score_diff= -pieceVal[stand_i];
    list0[ 0] = f_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
    list1[ 0] = e_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
    score_diff+=(pieceVal[0]=kkp[sq_bk0][sq_wk0][ kkp_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN) ]);
    list0[num14]=f_pawn+sq;
    list1[num14]=e_pawn+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_pawn+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,LANCE):{
    stand_i=2; score_diff= -pieceVal[stand_i];
    list0[ 2] = f_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
    list1[ 2] = e_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
    score_diff+=(pieceVal[2] = kkp[sq_bk0][sq_wk0][ kkp_hand_lance  + state.countPiecesOnStand(BLACK,LANCE) ]);
    list0[num14]=f_lance+sq;
    list1[num14]=e_lance+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_lance+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,KNIGHT):{
    stand_i=4; score_diff= -pieceVal[stand_i];
    list0[ 4] = f_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
    list1[ 4] = e_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
    score_diff+=(pieceVal[4] =kkp[sq_bk0][sq_wk0][ kkp_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT) ]);
    list0[num14]=f_knight+sq;
    list1[num14]=e_knight+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_knight+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,SILVER):{
    stand_i=6; score_diff= -pieceVal[stand_i];
    list0[ 6] = f_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
    list1[ 6] = e_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
    score_diff+=(pieceVal[6] = kkp[sq_bk0][sq_wk0][ kkp_hand_silver + state.countPiecesOnStand(BLACK,SILVER) ]);
    list0[num14]=f_silver+sq;
    list1[num14]=e_silver+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_silver+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,GOLD):{
    stand_i=8; score_diff= -pieceVal[stand_i];
    list0[ 8] = f_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
    list1[ 8] = e_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
    score_diff+=(pieceVal[8] = kkp[sq_bk0][sq_wk0][ kkp_hand_gold   + state.countPiecesOnStand(BLACK,GOLD) ]);
    list0[num14]=f_gold+sq;
    list1[num14]=e_gold+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_gold+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,BISHOP):{
    stand_i=10; score_diff= -pieceVal[stand_i];
    list0[10] = f_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
    list1[10] = e_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
    score_diff+=(pieceVal[10] = kkp[sq_bk0][sq_wk0][ kkp_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP) ]);
    list0[num14]=f_bishop+sq;
    list1[num14]=e_bishop+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_bishop+sq]);
    break;
  }
  case NEW_PTYPEO(BLACK,ROOK):{
    stand_i=12; score_diff= -pieceVal[stand_i];
    list0[12] = f_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
    list1[12] = e_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
    score_diff+=(pieceVal[12] = kkp[sq_bk0][sq_wk0][ kkp_hand_rook   + state.countPiecesOnStand(BLACK,ROOK) ]);
    list0[num14]=f_rook+sq;
    list1[num14]=e_rook+Inv(sq);
    score_diff+=(pieceVal[num14] = kkp[sq_bk0][sq_wk0][kkp_rook+sq]);
    break;
  }
  case NEW_PTYPEO(WHITE,PAWN):{
    stand_i=1; score_diff= -pieceVal[stand_i];
    list0[ 1] = e_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
    list1[ 1] = f_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
    score_diff+=(pieceVal[1] = -kkp[sq_bk1][sq_wk1][ kkp_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN) ]);
    list0[num14]=e_pawn+sq;
    list1[num14]=f_pawn+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_pawn+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,LANCE):{
    stand_i=3; score_diff= -pieceVal[stand_i];
    list0[ 3] = e_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
    list1[ 3] = f_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
    score_diff+=(pieceVal[3] = -kkp[sq_bk1][sq_wk1][ kkp_hand_lance  + state.countPiecesOnStand(WHITE,LANCE) ]);
    list0[num14]=e_lance+sq;
    list1[num14]=f_lance+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_lance+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,KNIGHT):{
    stand_i=5; score_diff= -pieceVal[stand_i];
    list0[ 5] = e_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
    list1[ 5] = f_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
    score_diff+=(pieceVal[5] = -kkp[sq_bk1][sq_wk1][ kkp_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT) ]);
    list0[num14]=e_knight+sq;
    list1[num14]=f_knight+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_knight+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,SILVER):{
    stand_i=7; score_diff= -pieceVal[stand_i];
    list0[ 7] = e_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
    list1[ 7] = f_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
    score_diff+=(pieceVal[7] = -kkp[sq_bk1][sq_wk1][ kkp_hand_silver + state.countPiecesOnStand(WHITE,SILVER) ]);
    list0[num14]=e_silver+sq;
    list1[num14]=f_silver+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_silver+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,GOLD):{
    stand_i=9; score_diff= -pieceVal[stand_i];
    list0[ 9] = e_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
    list1[ 9] = f_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
    score_diff+=(pieceVal[9] = -kkp[sq_bk1][sq_wk1][ kkp_hand_gold   + state.countPiecesOnStand(WHITE,GOLD) ]);
    list0[num14]=e_gold+sq;
    list1[num14]=f_gold+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_gold+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,BISHOP):{
    stand_i=11; score_diff= -pieceVal[stand_i];
    list0[11] = e_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
    list1[11] = f_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
    score_diff+=(pieceVal[11] = -kkp[sq_bk1][sq_wk1][ kkp_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP) ]);
    list0[num14]=e_bishop+sq;
    list1[num14]=f_bishop+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_bishop+Inv(sq)]);
    break;
  }
  case NEW_PTYPEO(WHITE,ROOK):{
    stand_i=13; score_diff= -pieceVal[stand_i];
    list0[13] = e_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
    list1[13] = f_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
    score_diff+=(pieceVal[13] = -kkp[sq_bk1][sq_wk1][ kkp_hand_rook   + state.countPiecesOnStand(WHITE,ROOK) ]);
    list0[num14]=e_rook+sq;
    list1[num14]=f_rook+Inv(sq);
    score_diff+=(pieceVal[num14] = -kkp[sq_bk1][sq_wk1][kkp_rook+Inv(sq)]);
    break;
  }
  default: assert(0);
  }
  int stand_index=stand_i*(stand_i+1)/2;

  int sq_bk = sq_bk0;
  int sq_wk = sq_bk1;
  int j0 = list0[stand_i];
  int j1 = list1[stand_i];
  int k0 = list0[num14];
  int k1 = list1[num14];
  score_diff -= piecePieceVal[stand_index+stand_i];
  score_diff += (piecePieceVal[stand_index+stand_i]=
		 PcPcOnSq( sq_bk, j0, j0 )-PcPcOnSq( sq_wk, j1, j1 ));
  score_diff += (piecePieceVal[num14_index+stand_i]=
		 PcPcOnSq( sq_bk, k0, j0 )-PcPcOnSq( sq_wk, k1, j1 ));
  score_diff += (piecePieceVal[num14_index+num14]=
		 PcPcOnSq( sq_bk, k0, k0 )-PcPcOnSq( sq_wk, k1, k1 ));
  for ( int i = 0; i < stand_i; i++ )
  {
    if(!valid[i]) continue;
    int l0 = list0[i];
    int l1 = list1[i];
    score_diff -= piecePieceVal[stand_index+i];
    score_diff += (piecePieceVal[stand_index+i]=
		   PcPcOnSq( sq_bk, j0, l0 )-PcPcOnSq( sq_wk, j1, l1 ));
    score_diff += (piecePieceVal[num14_index+i]=
		   PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
  }
  int i_index=stand_index;
  for ( int i = stand_i+1; i < num14; i++ ){
    i_index+=i;
    if(!valid[i]) continue;
    int l0 = list0[i];
    int l1 = list1[i];
    score_diff -= piecePieceVal[i_index+stand_i];
    score_diff += (piecePieceVal[i_index+stand_i]=
		   PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
    score_diff += (piecePieceVal[num14_index+i]=
		   PcPcOnSq( sq_bk, k0, l0 )-PcPcOnSq( sq_wk, k1, l1 ));
  }
  i_index=num14_index;
  for ( int i = num14+1; i < 54; i++ ){
    i_index+=i;
    if(!valid[i]) continue;
    int l0 = list0[i];
    int l1 = list1[i];
    score_diff -= piecePieceVal[i_index+stand_i];
    score_diff += (piecePieceVal[i_index+stand_i]=
		   PcPcOnSq( sq_bk, l0, j0 )-PcPcOnSq( sq_wk, l1, j1 ));
    score_diff += (piecePieceVal[i_index+num14]=
		   PcPcOnSq( sq_bk, l0, k0 )-PcPcOnSq( sq_wk, l1, k1 ));
  }

  fv_val=fv_val+score_diff;
}

void osl::Bonanza411Eval::recalc_fv(NumEffectState const& state)
{
  int score  = 0;
  int sq_bk0 = makeSquare(state.getKingPosition<BLACK>());
  int sq_wk0 = makeSquare(state.getKingPosition<WHITE>());
  int sq_bk1 = Inv(sq_wk0);
  int sq_wk1 = Inv(sq_bk0);

  list0[ 0] = f_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
  list1[ 0] = e_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN);
  pieceVal[0]=kkp[sq_bk0][sq_wk0][ kkp_hand_pawn   + state.countPiecesOnStand(BLACK,PAWN) ];

  list0[ 1] = e_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
  list1[ 1] = f_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN);
  pieceVal[1] = -kkp[sq_bk1][sq_wk1][ kkp_hand_pawn   + state.countPiecesOnStand(WHITE,PAWN) ];

  list0[ 2] = f_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
  list1[ 2] = e_hand_lance  + state.countPiecesOnStand(BLACK,LANCE);
  pieceVal[2] = kkp[sq_bk0][sq_wk0][ kkp_hand_lance  + state.countPiecesOnStand(BLACK,LANCE) ];

  list0[ 3] = e_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
  list1[ 3] = f_hand_lance  + state.countPiecesOnStand(WHITE,LANCE);
  pieceVal[3] = -kkp[sq_bk1][sq_wk1][ kkp_hand_lance  + state.countPiecesOnStand(WHITE,LANCE) ];

  list0[ 4] = f_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
  list1[ 4] = e_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT);
  pieceVal[4] =kkp[sq_bk0][sq_wk0][ kkp_hand_knight + state.countPiecesOnStand(BLACK,KNIGHT) ];

  list0[ 5] = e_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
  list1[ 5] = f_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT);
  pieceVal[5] = -kkp[sq_bk1][sq_wk1][ kkp_hand_knight + state.countPiecesOnStand(WHITE,KNIGHT) ];

  list0[ 6] = f_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
  list1[ 6] = e_hand_silver + state.countPiecesOnStand(BLACK,SILVER);
  pieceVal[6] = kkp[sq_bk0][sq_wk0][ kkp_hand_silver + state.countPiecesOnStand(BLACK,SILVER) ];

  list0[ 7] = e_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
  list1[ 7] = f_hand_silver + state.countPiecesOnStand(WHITE,SILVER);
  pieceVal[7] = -kkp[sq_bk1][sq_wk1][ kkp_hand_silver + state.countPiecesOnStand(WHITE,SILVER) ];

  list0[ 8] = f_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
  list1[ 8] = e_hand_gold   + state.countPiecesOnStand(BLACK,GOLD);
  pieceVal[8] = kkp[sq_bk0][sq_wk0][ kkp_hand_gold   + state.countPiecesOnStand(BLACK,GOLD) ];

  list0[ 9] = e_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
  list1[ 9] = f_hand_gold   + state.countPiecesOnStand(WHITE,GOLD);
  pieceVal[9] = -kkp[sq_bk1][sq_wk1][ kkp_hand_gold   + state.countPiecesOnStand(WHITE,GOLD) ];

  list0[10] = f_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
  list1[10] = e_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP);
  pieceVal[10] = kkp[sq_bk0][sq_wk0][ kkp_hand_bishop + state.countPiecesOnStand(BLACK,BISHOP) ];

  list0[11] = e_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
  list1[11] = f_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP);
  pieceVal[11] = -kkp[sq_bk1][sq_wk1][ kkp_hand_bishop + state.countPiecesOnStand(WHITE,BISHOP) ];

  list0[12] = f_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
  list1[12] = e_hand_rook   + state.countPiecesOnStand(BLACK,ROOK);
  pieceVal[12] = kkp[sq_bk0][sq_wk0][ kkp_hand_rook   + state.countPiecesOnStand(BLACK,ROOK) ];

  list0[13] = e_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
  list1[13] = f_hand_rook   + state.countPiecesOnStand(WHITE,ROOK);
  pieceVal[13] = -kkp[sq_bk1][sq_wk1][ kkp_hand_rook   + state.countPiecesOnStand(WHITE,ROOK) ];

  for(int i=0;i<14;i++){
    valid[i]=true;
  }

  // PAWN
  for(int num=0;num<40;num++){
    if(PtypeTraits<KING>::indexMin<=num && num<PtypeTraits<KING>::indexLimit){
      valid[num+14]=false;
      continue;
    }
    Piece p=state.getPieceOf(num);
    Position pos=p.position();
    if(pos.isPieceStand()){
      valid[num+14]=false;
      continue;
    }
    valid[num+14]=true;
    int sq=makeSquare(pos);
    switch(p.ptypeO()){
    case NEW_PTYPEO(BLACK,PAWN):{
      list0[num+14]=f_pawn+sq;
      list1[num+14]=e_pawn+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_pawn+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,LANCE):{
      list0[num+14]=f_lance+sq;
      list1[num+14]=e_lance+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_lance+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,KNIGHT):{
      list0[num+14]=f_knight+sq;
      list1[num+14]=e_knight+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_knight+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,SILVER):{
      list0[num+14]=f_silver+sq;
      list1[num+14]=e_silver+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_silver+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,GOLD):
    case NEW_PTYPEO(BLACK,PPAWN):
    case NEW_PTYPEO(BLACK,PLANCE):
    case NEW_PTYPEO(BLACK,PKNIGHT):
    case NEW_PTYPEO(BLACK,PSILVER):{
      list0[num+14]=f_gold+sq;
      list1[num+14]=e_gold+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_gold+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,BISHOP):{
      list0[num+14]=f_bishop+sq;
      list1[num+14]=e_bishop+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_bishop+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,PBISHOP):{
      list0[num+14]=f_horse+sq;
      list1[num+14]=e_horse+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_horse+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,ROOK):{
      list0[num+14]=f_rook+sq;
      list1[num+14]=e_rook+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_rook+sq];
      break;
    }
    case NEW_PTYPEO(BLACK,PROOK):{
      list0[num+14]=f_dragon+sq;
      list1[num+14]=e_dragon+Inv(sq);
      pieceVal[num+14] = kkp[sq_bk0][sq_wk0][kkp_dragon+sq];
      break;
    }
    case NEW_PTYPEO(WHITE,PAWN):{
      list0[num+14]=e_pawn+sq;
      list1[num+14]=f_pawn+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_pawn+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,LANCE):{
      list0[num+14]=e_lance+sq;
      list1[num+14]=f_lance+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_lance+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,KNIGHT):{
      list0[num+14]=e_knight+sq;
      list1[num+14]=f_knight+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_knight+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,SILVER):{
      list0[num+14]=e_silver+sq;
      list1[num+14]=f_silver+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_silver+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,GOLD):
    case NEW_PTYPEO(WHITE,PPAWN):
    case NEW_PTYPEO(WHITE,PLANCE):
    case NEW_PTYPEO(WHITE,PKNIGHT):
    case NEW_PTYPEO(WHITE,PSILVER):{
      list0[num+14]=e_gold+sq;
      list1[num+14]=f_gold+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_gold+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,BISHOP):{
      list0[num+14]=e_bishop+sq;
      list1[num+14]=f_bishop+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_bishop+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,PBISHOP):{
      list0[num+14]=e_horse+sq;
      list1[num+14]=f_horse+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_horse+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,ROOK):{
      list0[num+14]=e_rook+sq;
      list1[num+14]=f_rook+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_rook+Inv(sq)];
      break;
    }
    case NEW_PTYPEO(WHITE,PROOK):{
      list0[num+14]=e_dragon+sq;
      list1[num+14]=f_dragon+Inv(sq);
      pieceVal[num+14] = -kkp[sq_bk1][sq_wk1][kkp_dragon+Inv(sq)];
      break;
    }
    default: assert(0);
    }
  }

  int sq_bk = sq_bk0;
  int sq_wk = sq_bk1;
  int indexbase=0;
  for ( int i = 0; i < 54; i++ )
  {
    indexbase+=i;
    if(!valid[i]) continue;
    score +=pieceVal[i];
    int k0 = list0[i];
    int k1 = list1[i];
    for ( int j = 0; j <= i; j++ )
    {
      if(!valid[j]) continue;
      int l0 = list0[j];
      int l1 = list1[j];
      int v=(int)PcPcOnSq( sq_bk, k0, l0 )-(int)PcPcOnSq( sq_wk, k1, l1 );
      score +=v;
      piecePieceVal[indexbase+j]=v;
    }
  }
  fv_val=score;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
