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
#define PROOF_MAX 0xffffffffu
#define DISPROOF_MAX 0xffffffffu

// 反証数の定数: 詰んだ時には，詰の種類の区別に利用
#define NO_ESCAPE_DISPROOF (DISPROOF_MAX / 16)
#define CHECK_MATE_DISPROOF (NO_ESCAPE_DISPROOF - 1)
// 通常の反証数の上限
#define DISPROOF_LIMIT      (NO_ESCAPE_DISPROOF - 2)

// 証明数の定数: 反証された時には，不詰の種類の区別に利用
#define NO_CHECK_MATE_PROOF (PROOF_MAX / 16)
#define LOOP_DETECTION_PROOF  (NO_CHECK_MATE_PROOF - 1)
#define PAWN_CHECK_MATE_PROOF (NO_CHECK_MATE_PROOF - 2)
// 通常の証明数の上限
#define PROOF_LIMIT           (NO_CHECK_MATE_PROOF - 3)

    /**
     * 証明数(proof number)と反証数(disproof number).
     * 詰み局面と確定した時は proofNumber=0
     * 不詰み局面と確定した時は disProofNumber=0
     */
    typedef unsigned long long pdp_t;
#define MK_PROOF_DISPROOF(proof,disProof) \
  ((static_cast<pdp_t>(proof)<<PROOF_SHIFT)|static_cast<pdp_t>(disProof))
    enum ProofDisProof{
      CheckMate=MK_PROOF_DISPROOF(0,CHECK_MATE_DISPROOF),
      NoEscape=MK_PROOF_DISPROOF(0,NO_ESCAPE_DISPROOF),
      NoCheckMate=MK_PROOF_DISPROOF(NO_CHECK_MATE_PROOF,0),
      LoopDetection=MK_PROOF_DISPROOF(LOOP_DETECTION_PROOF,0),
      PawnCheckMate=MK_PROOF_DISPROOF(PAWN_CHECK_MATE_PROOF,0),
      CheckUnknown=MK_PROOF_DISPROOF(1,1),
    };
    const unsigned int BigProofNumber=PROOF_MAX;
  
    inline ProofDisProof makeProofDisProof(unsigned int proof, unsigned int disProof){
      assert(proof<=PROOF_MAX);
      assert(disProof<=DISPROOF_MAX);
      assert(!(proof==0 && disProof==0));
      return static_cast<ProofDisProof>(MK_PROOF_DISPROOF(proof,disProof));
    }
    inline unsigned int getProof(ProofDisProof proofDisProof){
      return static_cast<pdp_t>(proofDisProof)>>PROOF_SHIFT;
    }
    inline unsigned int getDisProof(ProofDisProof proofDisProof){
      return static_cast<pdp_t>(proofDisProof)&DISPROOF_MASK;
    }
    inline bool isCheckmateSuccess(ProofDisProof proofDisProof){
      return getProof(proofDisProof)==0;
    }
    inline bool isCheckmateFail(ProofDisProof proofDisProof){
      return (static_cast<pdp_t>(proofDisProof)&DISPROOF_MASK)==0;
    }
    inline bool isFinal(ProofDisProof proofDisProof){
      return isCheckmateSuccess(proofDisProof) ||
	isCheckmateFail(proofDisProof);
    }
    inline bool isUnknown(ProofDisProof proofDisProof){
      return !isFinal(proofDisProof);
    }

    /** 打歩詰めなら真 */
    inline bool isPawnDropFoul(const ProofDisProof& pdp, Move move)
    {
      return (pdp==NoEscape) 
	&& isOffBoard(getFrom(move))
	&& getPtype(move)==PAWN;
    }

    std::ostream& operator<<(std::ostream& os,const ProofDisProof proofDisProof);
  } // namespace checkmate

  using checkmate::NoCheckMate;
  using checkmate::isFinal;
  using checkmate::CheckMate;
  using checkmate::PawnCheckMate;
  using checkmate::getProof;
  using checkmate::getDisProof;
  using checkmate::ProofDisProof;
} // namespace osl
#endif // _PROOF_DISPROOF_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
