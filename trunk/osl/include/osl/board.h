#ifndef _BOARD_H
#define _BOARD_H
#include "osl/config.h"
#include "osl/player.h"
#include "osl/position.h"
#include "osl/offset32.h"
#include <cassert>
#include <iosfwd>

namespace osl 
{

  template<typename Xmask>
  inline void setPos(Xmask& mask,const Position pos){
    set(mask,pos.x());
  }
  
  template<typename Xmask>
  inline void clearPos(Xmask& mask,const Position pos){
    clear(mask,pos.x());
  }

#if 0  
  inline Offset operator-(const Position pos0){
    return static_cast<Offset>(-static_cast<int>(pos0));
  }
#endif  
  

}
#endif /* _BOARD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
