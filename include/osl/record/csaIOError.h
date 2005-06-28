/* csaIOError.h
 */
#ifndef _CSAIOERROR_H
#define _CSAIOERROR_H

#include <stdexcept>
#include <string>

namespace osl
{
  namespace record
  {
    namespace csa
    {
      struct CsaIOError : public std::runtime_error
      {
	CsaIOError(const std::string& w) : std::runtime_error(w)
	{
	}
      };
    } // namespace csa
  } // namespace record
  using record::csa::CsaIOError;
} // namespace osl

#endif /* _CSAIOERROR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
