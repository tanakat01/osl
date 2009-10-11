#ifndef _MOVE_VECTOR_H
#define _MOVE_VECTOR_H
#include "osl/move.h"
#include "osl/misc/fixedCapacityVector.h"
#include "osl/misc/random.h"
#include <iosfwd>
namespace osl
{
  namespace container
  {
    class MoveVector : public FixedCapacityVector<Move,Move::MaxUniqMoves>
    {
    public:
      void shuffle(){
	for(int i=0;i<(int)size();i++){
	  int j=i+osl::misc::random()%((int)size()-i);
	  Move t=(*this)[i];
	  (*this)[i]=(*this)[j];
	  (*this)[j]=t;
	}
      }
    };
    std::ostream& operator<<(std::ostream& os,MoveVector const& mv);
    bool operator<(const MoveVector& l, const MoveVector& r);
  } // namespace container
  using container::MoveVector;
} // namespace osl
#endif // _MOVE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
