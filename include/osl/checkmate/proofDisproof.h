#ifndef _PROOF_DISPROOF_H
#define _PROOF_DISPROOF_H

#include "osl/move.h"
#include <cassert>
#include <iosfwd>
namespace osl
{
  namespace checkmate
  {
#define PROOF_SHIFT 32l
#define DISPROOF_MASK 0xffffffffu
#define PROOF_MAX     (0xffffffffu / 16)
#define DISPROOF_MAX  (0xffffffffu / 16)

// 反証数の定数: 詰んだ時には，詰の種類の区別に利用
#define NO_ESCAPE_DISPROOF  (DISPROOF_MAX - 1)
#define CHECK_MATE_DISPROOF (DISPROOF_MAX - 2)
// 通常の反証数の上限
#define DISPROOF_LIMIT      (DISPROOF_MAX - 3)

// 証明数の定数: 反証された時には，不詰の種類の区別に利用
#define NO_CHECK_MATE_PROOF   (PROOF_MAX - 1)
#define PAWN_CHECK_MATE_PROOF (PROOF_MAX - 2)
#define LOOP_DETECTION_PROOF  (PROOF_MAX - 3)
// 通常の証明数の上限
#define PROOF_LIMIT           (PROOF_MAX - 4)

    /**
     * 証明数(proof number)と反証数(disproof number).
     * 詰み局面と確定した時は proofNumber=0
     * 不詰み局面と確定した時は disproofNumber=0
     */
    typedef unsigned long long pdp_t;
#define MK_PROOF_DISPROOF(proof,disproof) \
  ((static_cast<pdp_t>(proof)<<PROOF_SHIFT)|static_cast<pdp_t>(disproof))
    enum ProofDisproof{
      NoEscape      = MK_PROOF_DISPROOF(0, NO_ESCAPE_DISPROOF),
      Checkmate     = MK_PROOF_DISPROOF(0, CHECK_MATE_DISPROOF),
      NoCheckmate   = MK_PROOF_DISPROOF(NO_CHECK_MATE_PROOF,   0),
      PawnCheckmate = MK_PROOF_DISPROOF(PAWN_CHECK_MATE_PROOF, 0),
      LoopDetection = MK_PROOF_DISPROOF(LOOP_DETECTION_PROOF,  0),
      CheckUnknown  = MK_PROOF_DISPROOF(1, 1),
      /** 攻方にも受方にも不都合な仮想的な数 */
      BottomPdp     = MK_PROOF_DISPROOF(PROOF_MAX, DISPROOF_MAX),
    };
    const unsigned int BigProofNumber=PROOF_MAX;
  
    inline ProofDisproof makeProofDisproof(unsigned int proof, unsigned int disproof){
      assert(proof < PROOF_MAX);
      assert(disproof < DISPROOF_MAX);
      assert(proof || disproof);
      assert((proof == 0) ^ (disproof < DISPROOF_LIMIT));
      assert((disproof == 0) ^ (proof < PROOF_LIMIT));
      return static_cast<ProofDisproof>(MK_PROOF_DISPROOF(proof,disproof));
    }
    inline unsigned int getProof(ProofDisproof proofDisproof){
      return static_cast<pdp_t>(proofDisproof)>>PROOF_SHIFT;
    }
    inline unsigned int getDisproof(ProofDisproof proofDisproof){
      return static_cast<pdp_t>(proofDisproof)&DISPROOF_MASK;
    }
    inline bool isCheckmateSuccess(ProofDisproof proofDisproof){
      return getProof(proofDisproof)==0;
    }
    inline bool isCheckmateFail(ProofDisproof proofDisproof){
      return (static_cast<pdp_t>(proofDisproof)&DISPROOF_MASK)==0;
    }
    inline bool isFinal(ProofDisproof proofDisproof){
      return isCheckmateSuccess(proofDisproof) ||
	isCheckmateFail(proofDisproof);
    }
    inline bool isUnknown(ProofDisproof proofDisproof){
      return !isFinal(proofDisproof);
    }

    /** 打歩詰めなら真 */
    inline bool isPawnDropFoul(const ProofDisproof& pdp, Move move)
    {
      return (pdp==NoEscape) 
	&& isOffBoard(getFrom(move))
	&& (getPtype(move)==PAWN);
    }

    /**
     * l が r より攻方に都合が良い時に真
     */
    inline bool isBetterForAttack(const ProofDisproof& l, 
				  const ProofDisproof& r)
    {
      const unsigned int lp = getProof(l);
      const unsigned int rp = getProof(r);
      if (lp != rp)
	return lp < rp;
      return getDisproof(l) > getDisproof(r);
    }
    /**
     * l が r より受方に都合が良い時に真
     */
    inline bool isBetterForDefense(const ProofDisproof& l, 
				   const ProofDisproof& r)
    {
      const unsigned int ld = getDisproof(l);
      const unsigned int rd = getDisproof(r);
      if (ld != rd)
	return ld < rd;
      return getProof(l) > getProof(r);
    }

    /**
     * 攻方に都合が良い方を返す
     */
    inline ProofDisproof betterForAttack(const ProofDisproof& l, 
					 const ProofDisproof& r)
    {
      return (isBetterForAttack(l, r) ? l : r);
    }
    /**
     * 受方に都合が良い方を返す
     */
    inline ProofDisproof betterForDefense(const ProofDisproof& l, 
					  const ProofDisproof& r)
    {
      return (isBetterForDefense(l, r) ? l : r);
    }

    std::ostream& operator<<(std::ostream& os,
			     const ProofDisproof& proofDisproof);
  } // namespace checkmate

  using checkmate::NoCheckmate;
  using checkmate::isFinal;
  using checkmate::Checkmate;
  using checkmate::PawnCheckmate;
  using checkmate::getProof;
  using checkmate::getDisproof;
  using checkmate::ProofDisproof;
} // namespace osl
#endif // _PROOF_DISPROOF_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
