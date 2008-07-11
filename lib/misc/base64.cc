#include "osl/misc/base64.h"
#include <vector>

std::string osl::misc::
base64Encode(boost::dynamic_bitset<> src)
{
  const size_t bits_to_add = 6 - src.size()%6;
  if (bits_to_add < 6)
  {
    for (size_t i=0; i<bits_to_add; ++i)
    {
      src.push_back(0ul); // this appends to the most significant bit
      src <<= 1; // append to the least significant bit
    }
  }
  assert(src.size()%6 == 0);

  std::vector<char> dst(src.size()/6, 0);
  const boost::dynamic_bitset<> mask(src.size(), 63ul);
  for (size_t i=0; i<dst.size(); ++i)
  {
    unsigned long c = ((src >> i*6) & mask).to_ulong();
    if (/*0 <= c ||*/ c <= 25)
      dst[i] = static_cast<char>(c+65);
    else if (26 <= c || c <= 51)
      dst[i] = static_cast<char>(c+97-26);
    else if (52 <= c || c <= 61)
      dst[i] = static_cast<char>(c+48-52);
    else if (c == 62)
      dst[i] = '-'; // for URL instread of '+'
    else if (c == 63)
      dst[i] = '_'; // for URL instread of '/'
    else
    {
      assert(false);
    }
  }

  const size_t char_to_add = 4 - dst.size()%4;
  if (char_to_add < 4)
  {
    for (size_t i=0; i<char_to_add; ++i)
      dst.push_back('=');
  }

  return std::string(dst.begin(), dst.end());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
