#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/pdNtesukiRecord.tcc"
#include "osl/player.h"
#include <iostream>
#include <algorithm>


unsigned int osl::ntesuki::PdNtesukiRecord::
fixed_search_depth = 0;

unsigned int osl::ntesuki::PdNtesukiRecord::
inversion_cost = 0;

bool osl::ntesuki::PdNtesukiRecord::
use_dominance = false;

/* constructor
 */
osl::ntesuki::PdNtesukiRecord::
PdNtesukiRecord(signed short distance,
		const HashKey& key,
		const PieceStand& white_stand,
		RecordList* same_board_list)
  :  black_stand(key.getPieceStand()), white_stand(white_stand),
     distance(distance), key(key), same_board_list(same_board_list),
     visited(false), by_simulation(false),
     by_fixed_black(false), by_fixed_white(false),
     moves_generated(false),
     do_oracle_attack(true)
{
  std::fill(values_black.begin(), values_black.end(), ProofDisproof(1, 1));
  std::fill(values_white.begin(), values_white.end(), ProofDisproof(1, 1));

  std::fill(best_move_black.begin(), best_move_black.end(), (NtesukiMove*)NULL);
  std::fill(best_move_white.begin(), best_move_white.end(), (NtesukiMove*)NULL);
  std::fill(dominator_black.begin(), dominator_black.end(), (PdNtesukiRecord*)NULL);
  std::fill(dominator_white.begin(), dominator_white.end(), (PdNtesukiRecord*)NULL);
  std::fill(read_interpose.begin(), read_interpose.end(), false);
  std::fill(read_check_defense.begin(), read_check_defense.end(), false);

  std::fill(is_ntesuki_black.begin(), is_ntesuki_black.end(), false);
  std::fill(is_ntesuki_white.begin(), is_ntesuki_white.end(), false);

  std::fill(propagated_oracle_black.begin(), propagated_oracle_black.end(), false);
  std::fill(propagated_oracle_white.begin(), propagated_oracle_white.end(), false);
#ifdef USE_DOMINANCE
  lookup_same_board_list();
#endif
}

void
osl::ntesuki::PdNtesukiRecord::
lookup_same_board_list()
{
  for (RecordList::iterator it = same_board_list->begin();
       it != same_board_list->end(); it++)
  {
    if (&(*it) == this) continue;
    
    for (size_t pass_left = 0; pass_left < SIZE; pass_left++)
    {
      if (isDominatedByProofPieces<BLACK>(&(*it), pass_left)
	  && !it->getDominator<BLACK>(pass_left))
      {
	PieceStand ps = it->getPDPieces<BLACK>(pass_left);
	TRY_DFPN;
	setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			 it->getBestMove<BLACK>(pass_left), &(*it), false, &ps);
	CATCH_DFPN;
	return;	
      }
      else if (isDominatedByProofPieces<WHITE>(&(*it), pass_left)
	       && !it->getDominator<WHITE>(pass_left))
      {
	PieceStand ps = it->getPDPieces<WHITE>(pass_left);
	TRY_DFPN;
	setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			 it->getBestMove<WHITE>(pass_left), &(*it), false, &ps);
	CATCH_DFPN;
	return;
      }
    }
    for (int pass_left = (int)SIZE - 1; pass_left >= 0; pass_left--)
    {
      if (isDominatedByDisproofPieces<BLACK>(&(*it), pass_left)
	  && !it->getDominator<BLACK>(pass_left))
      {
	PieceStand ps = it->getPDPieces<BLACK>(pass_left);
	TRY_DFPN;
	setResult<BLACK>(pass_left, it->getValue<BLACK>(pass_left),
			 it->getBestMove<BLACK>(pass_left), &(*it), false, &ps);
	CATCH_DFPN;
	return;
      }
      else if (isDominatedByDisproofPieces<WHITE>(&(*it), pass_left)
	       && !it->getDominator<WHITE>(pass_left))
      {
	PieceStand ps = it->getPDPieces<WHITE>(pass_left);
	TRY_DFPN;
	setResult<WHITE>(pass_left, it->getValue<WHITE>(pass_left),
			 it->getBestMove<WHITE>(pass_left), &(*it), false, &ps);
	CATCH_DFPN;
	return;
      }
    }
  }
}


/* =============================================================================
 * 'slow' accessors
 */
const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValueSlow(const Player player, int i) const
{
  if (BLACK == player)
    return  values<BLACK>()[i];
  else
    return  values<WHITE>()[i];
}

const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
getValueOfTurn(int i) const
{
  return getValueSlow(turn(), i);
}

const osl::ntesuki::PdNtesukiResult
osl::ntesuki::PdNtesukiRecord::
valueBeforeFinal() const
{
  return value_before_final;
}

const osl::ntesuki::NtesukiMove*
osl::ntesuki::PdNtesukiRecord::
getBestMoveSlow(Player P, int i) const
{
  if (BLACK == P)
    return getBestMove<BLACK>(i);
  else
    return getBestMove<WHITE>(i);
}

bool
osl::ntesuki::PdNtesukiRecord::
isByFixedSlow(Player P) const
{
  if (P == BLACK)
    return isByFixed<BLACK>();
  else
    return isByFixed<WHITE>();
}

const osl::ntesuki::PdNtesukiRecord*
osl::ntesuki::PdNtesukiRecord::
getDominatorSlow(Player P, int i) const
{
  if (P == BLACK)
    return getDominator<BLACK>(i);
  else
    return getDominator<WHITE>(i);
}

osl::PieceStand
osl::ntesuki::PdNtesukiRecord::
getPDPiecesSlow(Player p, int pass_left) const
{
  if (p == BLACK)
    return pdpieces<BLACK>()[pass_left];
  else
    return pdpieces<WHITE>()[pass_left];
}

/* =============================================================================
 * explicit instantiation
 */
namespace osl
{
  namespace ntesuki
  {
    template
    void PdNtesukiRecord::
    setResult<BLACK>(int i,
		     const PdNtesukiResult& r,
		     const NtesukiMove *m,
		     const PdNtesukiRecord* d,
		     bool bs,
		     const PieceStand* psa,
		     const NumEffectState* state);
    template
    void PdNtesukiRecord::
    setResult<WHITE>(int i,
		     const PdNtesukiResult& r,
		     const NtesukiMove *m,
		     const PdNtesukiRecord* d,
		     bool bs,
		     const PieceStand* ps,
		     const NumEffectState* state);

    template
    void PdNtesukiRecord::
    setUpNode<BLACK>(NumEffectState& state,
		     NtesukiMoveGenerator *mg,
		     bool generate_move,
		     const Move last_move);

    template
    void PdNtesukiRecord::
    setUpNode<WHITE>(NumEffectState& state,
		     NtesukiMoveGenerator *mg,
		     bool generate_move,
		     const Move last_move);

    template
    const PdNtesukiRecord* PdNtesukiRecord::
    getDominator<BLACK>(int i) const;

    template
    const PdNtesukiRecord* PdNtesukiRecord::
    getDominator<WHITE>(int i) const;

    template
    bool PdNtesukiRecord::
    isNtesuki<BLACK>(int pass_left) const;

    template
    bool PdNtesukiRecord::
    isNtesuki<WHITE>(int pass_left) const;

    template
    void PdNtesukiRecord::
    setNtesuki<BLACK>(int pass_left);

    template
    void PdNtesukiRecord::
    setNtesuki<WHITE>(int pass_left);

    template
    bool PdNtesukiRecord::
    hasTriedPropagatedOracle<BLACK>(int pass_left) const;

    template
    bool PdNtesukiRecord::
    hasTriedPropagatedOracle<WHITE>(int pass_left) const;

    template
    void PdNtesukiRecord::
    triedPropagatedOracle<BLACK>(int pass_left);

    template
    void PdNtesukiRecord::
    triedPropagatedOracle<WHITE>(int pass_left);
    
    template
    PieceStand PdNtesukiRecord::
    getPDPieces<BLACK>(int pass_left) const;

    template
    PieceStand PdNtesukiRecord::
    getPDPieces<WHITE>(int pass_left) const;

    template
    void PdNtesukiRecord::
    setPDPieces<BLACK>(int pass_left,
		       const PieceStand p);
    template
    void PdNtesukiRecord::
    setPDPieces<WHITE>(int pass_left,
		       const PieceStand p);

    template
    bool PdNtesukiRecord::
    isLoopWithPath<BLACK>(int pass_left,
			  const PathEncoding& path) const;
    template
    bool PdNtesukiRecord::
    isLoopWithPath<WHITE>(int pass_left,
			  const PathEncoding& path) const;

    template
    void  PdNtesukiRecord::
    setLoopWithPath<BLACK>(int pass_left,
			   const PathEncoding& path);

    template
    void  PdNtesukiRecord::
    setLoopWithPath<WHITE>(int pass_left,
			   const PathEncoding& path);

    template
    const NtesukiMoveList& PdNtesukiRecord::
    movesForSimulation<BLACK>(int pass_left) const;

    template
    const NtesukiMoveList& PdNtesukiRecord::
    movesForSimulation<WHITE>(int pass_left) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueWithPath<BLACK>(int max_pass_left, const PathEncoding path) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueWithPath<WHITE>(int max_pass_left, const PathEncoding pat) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueOr<BLACK>(int max_pass_left, const PathEncoding path,
		      IWScheme iwscheme) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueOr<WHITE>(int max_pass_left, const PathEncoding pat,
		      IWScheme iwscheme) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueAnd<BLACK>(int max_pass_left, const PathEncoding pat,
		       IWScheme iwscheme, PSScheme psscheme) const;

    template
    const PdNtesukiResult PdNtesukiRecord::
    getValueAnd<WHITE>(int max_pass_left, const PathEncoding pat,
		       IWScheme iwscheme, PSScheme psscheme) const;


    std::ostream&
    operator<<(std::ostream& os, const PdNtesukiRecord& record)
    {
      os << "player:\t"  << record.key.turn() << "\n"
	 << "visited:\t"  << record.isVisited() << "\n"
	 << "distance:\t"  << record.distance << "\n"
	 << record.key << "\n"
	 << record.black_stand << "\n"
	 << record.white_stand << "\n";


      for(size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
      {
	os << i << " B\tmove("
	   << record.getBestMove<BLACK>(i) << ")\t"
	   << record.getValue<BLACK>(i) << "\tdom("
	   << record.getDominator<BLACK>(i) << ")\t"
	   << record.getPDPieces<BLACK>(i)
	   << "\n"
	   << i << " W\tmove("
	   << record.getBestMove<WHITE>(i) << ")\t"
	   << record.getValue<WHITE>(i) << "\tdom("
	   << record.getDominator<WHITE>(i) << ")\t"
	   << record.getPDPieces<WHITE>(i)
	   << "\n";
      }
      return os;
    }

    std::ostream&
    operator<<(std::ostream& os,
	       const PdNtesukiRecord::IWScheme& s)
    {
      switch (s)
      {
      case PdNtesukiRecord::no_iw: os << "no_widening";
	break;
      case PdNtesukiRecord::strict_iw: os << "iterative_widening";
	break;
      case PdNtesukiRecord::pn_iw: os << "pnbased_widening";
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }
      return os;
    }

    std::istream&
    operator>>(std::istream& is,
	       PdNtesukiRecord::IWScheme& s)
    {
      std::string token;
      is >> token;

      switch (token[0])
      {
      case 'n':
	s = PdNtesukiRecord::no_iw;
	break;
      case 'i':
	s = PdNtesukiRecord::strict_iw;
	break;
      case 'p':
	s = PdNtesukiRecord::pn_iw;
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }
      return is;
    }

    std::ostream&
    operator<<(std::ostream& os,
	       const PdNtesukiRecord::PSScheme& s)
    {
      switch (s)
      {
      case PdNtesukiRecord::no_ps: os << "single_lambda";
	break;
      case PdNtesukiRecord::pn_ps: os << "dual_lambda";
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }
      return os;
    }

    std::istream&
    operator>>(std::istream& is,
	       PdNtesukiRecord::PSScheme& s)
    {
      std::string token;
      is >> token;

      switch (token[0])
      {
      case 'n':
      case 's':
	s = PdNtesukiRecord::no_ps;
	break;
      case 'p':
      case 'd':
	s = PdNtesukiRecord::pn_ps;
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }
      return is;
    }

    std::ostream&
    operator<<(std::ostream& os,
	       const PdNtesukiRecord::ISScheme& s)
    {
      switch (s)
      {
      case PdNtesukiRecord::no_is: os << "katagyoku";
	break;
      case PdNtesukiRecord::tonshi_is: os << "tonshi-only";
	break;
      case PdNtesukiRecord::delay_is: os << "delay-inversion";
	break;
      case PdNtesukiRecord::normal_is: os << "full-inversion";
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }

      return os;
    }

    std::istream&
    operator>>(std::istream& is,
	       PdNtesukiRecord::ISScheme& s)
    {
      std::string token;
      is >> token;

      switch (token[0])
      {
      case 'n':
	s = PdNtesukiRecord::no_is;
	break;
      case 't':
	s = PdNtesukiRecord::tonshi_is;
	break;
      case 'd':
	s = PdNtesukiRecord::delay_is;
	break;
      case 'f':
	s = PdNtesukiRecord::normal_is;
	break;
      default:
	throw std::runtime_error("cannot parse string");
      }
      return is;
    }

  }
}
