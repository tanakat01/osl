#ifndef _LOKI_H
#define _LOKI_H
// Int2Type by LOKI
template<int v>
struct Int2Type{
  enum { value=v };
}; 

template<typename T>
struct Type2Type{
}; 

struct EmptyType{};

#endif
