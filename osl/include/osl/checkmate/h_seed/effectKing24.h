/* nearKing24.h
 */
#ifndef CHECKMATE_H_SEED_EFFECTKING24
#define CHECKMATE_H_SEED_EFFECTKING24

#include "osl/checkmate/h_seed/features.h"
#include "osl/state/numEffectState.h"
#include "osl/pieceStand.h"
#include "osl/misc/carray.h"
#include <iosfwd>

namespace osl
{
  namespace checkmate
  {
    namespace h_seed
    {
      /**
       * 5x5近傍の利き+持駒
       */
      class EffectKing24 : public Features
      {
      public:
	enum {
	  CASTLE_INDEX = 0,
	  CASTLE_SIZE = 24,	// 守備駒の有無のみ
	  ATTACK_EFFECT_INDEX = CASTLE_INDEX + CASTLE_SIZE,
	  EFFECT_SIZE = 24,	
	  DEFENSE_EFFECT_INDEX = ATTACK_EFFECT_INDEX + EFFECT_SIZE,
	  ATTACK_STAND_INDEX = DEFENSE_EFFECT_INDEX + EFFECT_SIZE,
	  ATTACK_STAND_SIZE = 7,
	  DEFENSE_STAND_INDEX = ATTACK_STAND_INDEX + ATTACK_STAND_SIZE,
	  DEFENSE_STAND_SIZE = 7,
	  MAX_INDEX = DEFENSE_STAND_INDEX + DEFENSE_STAND_SIZE,
	};
      private:
	CArray<bool,24> castle;
	CArray<char,24> attack_effect;
	CArray<char,24> defense_effect;
	PieceStand attack_stand, defense_stand;
	Player defender;
      
      public:
	EffectKing24() {}
	EffectKing24(const NumEffectState& state, Player defender)
	{
	  init(state, defender);
	}
      
	~EffectKing24() {}
      
	void init(const NumEffectState& state, const Player defender);
	void load(std::istream&);
	void save(std::ostream&) const;
      private:
	void set_stands(const NumEffectState& state);
	void set_castle(const NumEffectState& state);
	void set_location(const NumEffectState& state, Position, Offset);
      public:
	static int offset2index(Offset offset);
      public:
	int maxIndex() const;
	const char *name() const;
	const stat::SparseInstance makeInstance() const;
      };

    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

#endif /* CHECKMATE_H_SEED_EFFECTKING24 */
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
