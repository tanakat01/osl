/* nearKing24.h
 */
#ifndef CHECKEVAL_NEARKING24
#define CHECKEVAL_NEARKING24

#include "osl/numEffectState.h"
#include "osl/pieceStand.h"
#include "osl/pieceEval.h"
#include "osl/carray.h"
#include "osl/stl/vector.h"
#include <iosfwd>

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      class NearKing24;
      std::ostream& operator<<(std::ostream& os, const NearKing24& n);
      std::istream& operator>>(std::istream& is, NearKing24& n);

      /**
       * 5x5近傍+利き+持駒+玉位置
       */
      class NearKing24
      {
	friend std::ostream& operator<<(std::ostream& os, const NearKing24& n);
	friend std::istream& operator>>(std::istream& is, NearKing24& n);
      public:
	enum {
	  CASTLE_INDEX = 0,
	  CASTLE_SIZE = 24*PTYPEO_SIZE,
	  EFFECT_INDEX = CASTLE_INDEX + CASTLE_SIZE,
	  EFFECT_SIZE = 24,
	  KING_INDEX = EFFECT_INDEX + EFFECT_SIZE,
	  KING_SIZE = 81,
	  ATTACK_STAND_INDEX = KING_INDEX + KING_SIZE,
	  ATTACK_STAND_SIZE = 7,
	  DEFENSE_STAND_INDEX = ATTACK_STAND_INDEX + ATTACK_STAND_SIZE,
	  DEFENSE_STAND_SIZE = 7,
	  MATERIAL_INDEX = DEFENSE_STAND_INDEX + DEFENSE_STAND_SIZE,
	  MAX_INDEX = MATERIAL_INDEX + 1,
	};
      private:
	PtypeO castle[24];
	char attack_effect[24];
	Position king_position;
	PieceStand attack_stand, defense_stand;
	int material_balance;
	Player defender;
      
      public:
	NearKing24() {}
	NearKing24(const NumEffectState& state, Player defender)
	{
	  init(state, defender);
	}
      
	~NearKing24() {}
      
	void init(const NumEffectState& state, const Player defender);
      private:
	void set_stands(const NumEffectState& state);
	void set_castle(const NumEffectState& state);
	void set_location(const NumEffectState& state, int dx, int dy);
      public:
	/**
	 * 守備側をBLACK, 攻方をWHITEにしたptypeo に変換.
	 * @param pl 守備側
	 */
	PtypeO relative_ptypeo(PtypeO ptypeo)
	{
	  const Ptype ptype = getPtype(ptypeo);
	  if (! isPiece(ptype))
	    return ptypeo;
	  if (getOwner(ptypeo) == defender)
	    return newPtypeO(BLACK, ptype);
	  return newPtypeO(WHITE, ptype);
	}
      private:
	static int offset2index(Offset offset);
      public:
	static void print_stand(std::ostream& os, PieceStand stand);
	static void input_stand(std::istream& is, PieceStand& stand);

	typedef CArray<signed char, NearKing24::MAX_INDEX> instance_t;
	typedef vector<std::pair<int,int> > instance2_t;

	/**
	 * 1次のベクトル
	 */
	instance_t make_instance() const;
	static double dot_product(const instance_t& a, const double *w)
	{
	  double sum = 0;
	  for (int i=0; i<NearKing24::MAX_INDEX; ++i)
	    sum += a[i]*w[i];
	  return sum;
	}
	/**
	 * 2次
	 */
	static instance2_t make_instance2(const instance_t& a);
	static double dot_product(const instance2_t& a2, const double *w)
	{
	  double sum = 0;
	  for (unsigned int i=0; i<a2.size(); ++i)
	    sum += a2[i].second*w[a2[i].first];
	  return sum;
	}
      
      };

      struct NearKing24Estimator2
      {
	/** 攻撃側の move に対する proof_number と disproof_number を予想する */
	static void attackH(Player attacker, NumEffectState& state, Move move, 
			    unsigned int& proof_number, unsigned int& disproof_number)
	{
	  proof_number = 1;
	  disproof_number = 1;
#if 1
	  estimate(attacker, state, move, proof_number, disproof_number);
#endif
	}
      
	/** 防御側の move に対する proof_number と disproof_number を予想する */
	static void defenseH(Player attacker, NumEffectState& state, Move move, 
			     unsigned int& proof_number, unsigned int& disproof_number)
	{
	  proof_number = 1;
	  disproof_number = 1;
#if 0
	  estimate(attacker, state, move, proof_number, disproof_number);
#endif
	}
	enum { wlength = NearKing24::MAX_INDEX*NearKing24::MAX_INDEX };
	typedef CArray<double,wlength> weights_t;
	static weights_t proof_weights;
	static weights_t disproof_weights;
	static double proof_intercept, disproof_intercept;
	static int saturate(double v)
	{
	  const int val = static_cast<int>(v);
	  return std::max(1, std::min(20, val));
	}
	static void estimate(Player attacker, NumEffectState& state, Move move, 
			     unsigned int& proof_number, unsigned int& disproof_number);

	static void load(const char *filename, weights_t& w, double& intercept);
	static void init(const char *proof_weights_filename, 
			 const char *disproof_weights_filename);
      };

    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* CHECKEVAL_NEARKING24 */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
