/* checkHashTable.h
 */
#ifndef _CHECKHASHTABLE_H
#define _CHECKHASHTABLE_H

// TODO: checkHashTableFwd.h を作って依存関係を減らす
#define USE_SIMPLE_CHECK_HASH_TABLE
#ifndef USE_SIMPLE_CHECK_HASH_TABLE
#  include "osl/checkmate/arrayCheckHashTable.h"
typedef osl::ArrayCheckHashTable CheckHashTable;
#else
#  include "osl/checkmate/simpleCheckHashTable.h"
typedef osl::SimpleCheckHashTable CheckHashTable;
#endif

#endif /* _CHECKHASHTABLE_H */
