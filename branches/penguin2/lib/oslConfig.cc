/* oslConfig.cc
 */
#include "osl/oslConfig.h"

const char * osl::OslConfig::home_c_str()
{
  return OSL_HOME;
}

const std::string osl::OslConfig::home()
{
  return home_c_str();
}

const char *osl::OslConfig::openingBook()
{
  static std::string opening = home() + "/data/joseki.dat";
  return opening.c_str();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
