/* nearKing24.h
 */
#ifndef CHECKMATE_H_SEED_NEARKING24
#define CHECKMATE_H_SEED_NEARKING24

#include "osl/checkmate/h_seed/features.h"
#include "osl/numEffectState.h"
#include "osl/pieceStand.h"
#include "osl/carray.h"
#include <iosfwd>

namespace osl
{
  namespace checkmate
  {
    namespace h_seed
    {
      class NearKing24;
      std::ostream& operator<<(std::ostream& os, const NearKing24& n);
      std::istream& operator>>(std::istream& is, NearKing24& n);

      struct NearKing24Index
      {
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
	  MAX_INDEX_LINEAR = MATERIAL_INDEX + 1,
	};
      };

      /**
       * 5x5近傍+利き+持駒+玉位置
       */
      class NearKing24 : public NearKing24Index	// 本当は良くない継承
      {
	friend std::ostream& operator<<(std::ostream& os, const NearKing24& n);
	friend std::istream& operator>>(std::istream& is, NearKing24& n);
      public:
      private:
	CArray<PtypeO,24> castle;
	CArray<char,24> attack_effect;
	Position king_position;
	PieceStand attack_stand, defense_stand;
	int material_balance;
	Player defender;
      
      public:
	enum { MAX_INDEX = MAX_INDEX_LINEAR };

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
	 * @param defender 守備側
	 */
	static PtypeO relative_ptypeo(PtypeO ptypeo, Player defender)
	{
	  const Ptype ptype = getPtype(ptypeo);
	  if (! isPiece(ptype))
	    return ptypeo;
	  if (getOwner(ptypeo) == defender)
	    return newPtypeO(BLACK, ptype);
	  return newPtypeO(WHITE, ptype);
	}
	PtypeO relative_ptypeo(PtypeO ptypeo)
	{
	  return relative_ptypeo(ptypeo, defender);
	}
      private:
	static int offset2index(Offset offset);
      public:
	static void print_stand(std::ostream& os, PieceStand stand);
	static void input_stand(std::istream& is, PieceStand& stand);

	/**
	 * 1次のベクトル
	 */
	const stat::SparseInstance make_instance() const;
	/**
	 * 2次
	 */
	static const stat::SparseInstance make_instance2(const stat::SparseInstance& a);
      
      };

      class NearKing24Linear : public Features, public NearKing24Index	// 本当は良くない継承
      {
	NearKing24 castle;
      public:
	enum { MAX_INDEX = NearKing24::MAX_INDEX };

	~NearKing24Linear();

	void init(const NumEffectState& state, const Player defender);
	void load(std::istream&);
	void save(std::ostream&) const;

	const stat::SparseInstance makeInstance() const;
	const char *name() const;
	int maxIndex() const;
      };

      class NearKing24Squares : public Features, public NearKing24Index	// 本当は良くない継承
      {
	NearKing24 castle;
      public:
	enum { MAX_INDEX = NearKing24::MAX_INDEX * NearKing24::MAX_INDEX };

	~NearKing24Squares();

	void init(const NumEffectState& state, const Player defender);
	void load(std::istream&);
	void save(std::ostream&) const;

	const stat::SparseInstance makeInstance() const;
	const char *name() const;
	int maxIndex() const;
      };
      
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* CHECKMATE_H_SEED_NEARKING24 */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
