/* position.h
 */
#ifndef _POSITION_H
#define _POSITION_H

namespace osl {

  enum Position{
    OFFBOARD=0,
    POSITION_MIN=0,
    POSITION_SIZE=0x100
  };
  
  inline bool isOffBoard(Position pos){
    return pos==OFFBOARD;
  }

} // namespace osl

#endif /* _POSITION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
