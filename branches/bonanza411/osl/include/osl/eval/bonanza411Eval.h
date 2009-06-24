/* bonanza411Eval.h
 */
#ifndef _BONANZA411EVAL_H
#define _BONANZA411EVAL_H
#include "osl/state/numEffectState.h"
#include "osl/progress/progress32.h"
#include "osl/progress/progress16.h"
#include "osl/stl/vector.h"
#include "osl/misc/carray.h"

namespace osl
{
  namespace eval
  {
    /**
     * Bonanza411¤ÎÉ¾²Á´Ø¿ô¤ò°Ü¿¢¤¹¤ë
     */
    class Bonanza411Eval
    {
      int material;
      int fv_val;
      static const int p_value[32];
      enum { FV_SCALE=32 };
      enum { nhand = 7, nfile = 9,  nrank = 9,  nsquare = 81 };
      enum { f_hand_pawn   =    0,
	     e_hand_pawn   =   19,
	     f_hand_lance  =   38,
	     e_hand_lance  =   43,
	     f_hand_knight =   48,
	     e_hand_knight =   53,
	     f_hand_silver =   58,
	     e_hand_silver =   63,
	     f_hand_gold   =   68,
	     e_hand_gold   =   73,
	     f_hand_bishop =   78,
	     e_hand_bishop =   81,
	     f_hand_rook   =   84,
	     e_hand_rook   =   87,
	     fe_hand_end   =   90,
	     f_pawn        =   81,
	     e_pawn        =  162,
	     f_lance       =  225,
	     e_lance       =  306,
	     f_knight      =  360,
	     e_knight      =  441,
	     f_silver      =  504,
	     e_silver      =  585,
	     f_gold        =  666,
	     e_gold        =  747,
	     f_bishop      =  828,
	     e_bishop      =  909,
	     f_horse       =  990,
	     e_horse       = 1071,
	     f_rook        = 1152,
	     e_rook        = 1233,
	     f_dragon      = 1314,
	     e_dragon      = 1395,
	     fe_end        = 1476,

	     kkp_hand_pawn   =   0,
	     kkp_hand_lance  =  19,
	     kkp_hand_knight =  24,
	     kkp_hand_silver =  29,
	     kkp_hand_gold   =  34,
	     kkp_hand_bishop =  39,
	     kkp_hand_rook   =  42,
	     kkp_hand_end    =  45,
	     kkp_pawn        =  36,
	     kkp_lance       = 108,
	     kkp_knight      = 171,
	     kkp_silver      = 252,
	     kkp_gold        = 333,
	     kkp_bishop      = 414,
	     kkp_horse       = 495,
	     kkp_rook        = 576,
	     kkp_dragon      = 657,
	     kkp_end         = 738 };

      enum { pos_n = fe_end * ( fe_end + 1 ) / 2 };
      static const int pc_on_sq_size=nsquare * pos_n;
      static const int kkp_size=nsquare * nsquare * kkp_end;
      static short pc_on_sq[nsquare][fe_end*(fe_end+1)/2];
      static short kkp[nsquare][nsquare][kkp_end];
      CArray<int,54> list0,list1;
      CArray<bool,54> valid; 
      CArray<int,54> pieceVal;
      CArray<int,54*55/2> piecePieceVal;
    public:
      explicit Bonanza411Eval(const NumEffectState& state);
      int value() const
      {
	return (material+fv_val/FV_SCALE)*2;
      }
      static bool setUp(const char *filename);
      static bool setUp();
      /**
       * ptypeO¤Î¶ð¤¬capture¤µ¤ì¤¿»þ¤ÎÉ¾²ÁÃÍ¤ÎÁý¸º
       */
      static int captureValue(PtypeO ptypeO){
	return (p_value[ptypeOIndex(captured(ptypeO))]-
		p_value[ptypeOIndex(ptypeO)])*2;
      }
      void addVal(int d) { material+=d; }
      void recalc_fv(NumEffectState const& state);
      void update_drop(NumEffectState const& state,Move last_move);
      void update_capture(NumEffectState const& state,Move last_move);
      void update_simple(NumEffectState const& state,Move last_move);
      void update(const NumEffectState& new_state, Move last_move)
      {
	if (last_move.isPass())
	  return;
	if (last_move.isDrop()){
	  update_drop(new_state,last_move);
	  return;
	}
	addVal(p_value[ptypeOIndex(last_move.ptypeO())]
	       - p_value[ptypeOIndex(last_move.oldPtypeO())]);
	if (last_move.capturePtype() != PTYPE_EMPTY) {
	  const PtypeO capture_ptypeo = last_move.capturePtypeO();
	  addVal(p_value[ptypeOIndex(captured(capture_ptypeo))]
		 - p_value[ptypeOIndex(capture_ptypeo)]);
	}
	if(last_move.ptype()==KING){
	  recalc_fv(new_state);
	}
	else if(last_move.capturePtype()!=PTYPE_EMPTY){
	  update_capture(new_state,last_move);
	}
	else
	  update_simple(new_state,last_move);
      }
      static bool& initializationFlag()
      {
	static bool flag=false;
	return flag;
      }
      static bool initialized() { return initializationFlag(); } // read only
      static int infty()
      {
	return 57984 * 16;
      }
      /**
       * dummy definitions
       */
      const PieceMask pins(Player) const { return PieceMask(); }
      const Progress32 progress32() const { return Progress32(0); }
      const Progress16 progress16() const { return Progress16(0); }
      static int seeScale() { return 1; }
      static int makeSquare(Position pos)
      {
	assert(pos.isOnBoard());
	int x=pos.x(), y=pos.y();
	int sq=(y-1)*9+(9-x);
	assert(0<=sq && sq<81);
	return sq;
      }
      static int Inv(int sq)
      {
	return nsquare-1-sq;
      }
      static int PcPcOnSq(int k, int i, int j){
	if(j>i){
	  return pc_on_sq[k][j*(j+1)/2+i];
	}
	return pc_on_sq[k][i*(i+1)/2+j];
      }
    };
  } // namespace eval
  using eval::Bonanza411Eval;
} // namespace osl
#endif  /*  _BONANZA411EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
