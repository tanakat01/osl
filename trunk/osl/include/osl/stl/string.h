/* string.h
 */
#ifndef STRING_H
#define STRING_H

#include <vector>
#include "osl/stl/pool_allocator.h"

namespace osl
{
  struct string : public std::basic_string<char,std::char_traits<char>, pool_allocator<char> >
  {
    typedef std::basic_string<char,std::char_traits<char>,pool_allocator<char> > base_t;
    string() {}
    string(const char* str) : base_t(str)
    {
    }
    string(base_t const& str) : base_t(str.c_str()){
    }
    string(int size,char c) : base_t(size,c){
    }
  };
}

#endif /* STRING_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
