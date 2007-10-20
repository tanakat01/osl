/* ratedMove.h
 */
#ifndef OSL_RATEDMOVE_H
#define OSL_RATEDMOVE_H

#include "osl/move.h"
#include <iosfwd>

namespace osl
{
  namespace rating
  {
    class RatedMove
    {
      Move my_move;
      int my_rating;
    public:
      RatedMove(Move move, int rating) : my_move(move), my_rating(rating)
      {
      }
      RatedMove() : my_rating(0) {}
      void setRating(int rating)  { my_rating = rating; }

      const Move move()const{ return my_move; }
      int rating()const{ return my_rating; }
    };

    std::ostream& operator<<(std::ostream& os, RatedMove const& moveLogProb);

    inline bool operator==(RatedMove const& lhs, RatedMove const& rhs)
    {
      return lhs.move()==rhs.move() && lhs.rating()==rhs.rating();
    }
    inline bool operator<(RatedMove const& lhs, RatedMove const& rhs)
    {
      if (lhs.rating() != rhs.rating())
	return lhs.rating() < rhs.rating();
      return lhs.move() < rhs.move();
    }
    inline bool operator>(RatedMove const& lhs, RatedMove const& rhs)
    {
      if (lhs.rating() != rhs.rating())
	return lhs.rating() > rhs.rating();
      return lhs.move() < rhs.move();
    }
  }
  using rating::RatedMove;
} // namespace osl


#endif /* OSl_RATEDMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
