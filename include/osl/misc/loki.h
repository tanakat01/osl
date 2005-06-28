#ifndef _LOKI_H
#define _LOKI_H

namespace osl
{
  namespace misc
  {
// Int2Type by LOKI
    template<int v>
    struct Int2Type{
      enum { value=v };
    }; 

    template<typename T>
    struct Type2Type{
    }; 

    struct EmptyType{};
  } // namespace misc
  using misc::Int2Type;
} // namespace osl
#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

