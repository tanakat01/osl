#include "osl/piece.h"
#include "osl/pieceMask.h"
#include <iostream>
#include <iomanip>

namespace osl{
  bool operator==(const PieceMask &m1, const PieceMask &m2){
    return m1.getMask(0)==m2.getMask(0) && m1.getMask(1)==m2.getMask(1);
  }
  PieceMask operator&(const PieceMask &m1, const PieceMask &m2){
#ifdef FAST_INT64
    return PieceMask(m1.getMask(0)&m2.getMask(0));
#else
    return PieceMask(m1.getMask(0)&m2.getMask(0),
		     m1.getMask(1)&m2.getMask(1));
#endif
  }

  std::ostream& operator<<(std::ostream& os,const PieceMask& pieceMask){
#ifdef FAST_INT64
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(12) << pieceMask.getMask(0)
	      << std::setbase(10) << ')';
#else
    return os << '(' << std::setbase(16) << std::setfill('0') 
	      << std::setw(4) << pieceMask.getMask(1)
	      << std::setw(8) << pieceMask.getMask(0) << std::setbase(10) << ')';
#endif
  }
#if 0
  std::ostream& operator<<(std::ostream& os,const PieceMask pieceMask){
    os << "PieceMask(";
    for(int i=0;i<32;i++)
      os << ((pieceMask.getMask(0)>>i)&1);
    os << ',';
    for(int i=0;i<PIECE_SIZE-32;i++)
      os << ((pieceMask.getMask(1)>>i)&1);
    return os << ')';
  }
#endif
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
