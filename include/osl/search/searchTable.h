/* searchTable.h
 */
#ifndef _SEARCH_TABLE_H
#define _SEARCH_TABLE_H

namespace osl
{
  namespace search
  {
    struct SearchTable
    {
      /** 通常のどの探索よりも深い値 */
      static const int CheckMateSpecialDepth = 10000;
    };

  } // namespace search
} // namespace osl

#endif /* _SEARCH_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
