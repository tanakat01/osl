#include "osl/hashKey.h"
#include "osl/perfmon.h"
#include <boost/scoped_ptr.hpp>

using namespace osl;

#if 0
#  include "osl/simpleCheckHashTable.h"
#else
#include "osl/checkHashRecord.h"
#include <ext/slist>
inline bool unused(const HashKey& key)
{
  return key.value(0) == 0;
}

struct SimpleCheckHashTable
{
  typedef std::pair<HashKey,CheckHashRecord> element_t;
  typedef __gnu_cxx::slist<element_t> list_t;
  struct ElementList
  {
    element_t elem;
    list_t list;
  };
  static const size_t size = 1572869ul;
  ElementList buckets[size];
  CheckHashRecord* find(const HashKey& key)
  {
    size_t h = key.value(0)%size;
    ElementList& e = buckets[h];
    if (e.elem.first == key)
      return &e.elem.second;
    for (list_t::iterator p=e.list.begin(); p!=e.list.end(); ++p)
    {
      if (p->first == key)
	return &p->second;
    }
    return 0;
  }
  CheckHashRecord* allocate(const HashKey& key)
  {
    size_t h = key.value(0)%size;
    ElementList& e = buckets[h];
    if (e.elem.first == key)
      return &e.elem.second;
    if (unused(e.elem.first))
    {
      e.elem.first = key;
      return &e.elem.second;
    }
    for (list_t::iterator p=e.list.begin(); p!=e.list.end(); ++p)
    {
      if (p->first == key)
	return &p->second;
    }
    e.list.push_front(std::make_pair(key,CheckHashRecord()));
    return &e.list.front().second;
  }
};
#endif

inline HashKey makeKey(size_t i)
{
  return HashKey(1+i-i/4,i,i,i); // v[0] がたまに重なるように
}

template <bool findAfter, bool findAgain>
void test(size_t n)
{
  // stack に置くには大きすぎる
  boost::scoped_ptr<SimpleCheckHashTable> table(new SimpleCheckHashTable());
  clock_start();
  for (size_t i=0; i<n; ++i)
  {
    const HashKey& k = makeKey(i);
    /*CheckHashRecord *record =*/ table->allocate(k);
    if (findAfter)
      table->find(k);
  }
  if (findAgain)
  {
    for (size_t i=0; i<n; ++i)
    {
      const HashKey& k = makeKey(i);
      table->find(k);
    }
  }
  clock_stop("total", n);
}

int main(int argc, char **argv)
{
  int numEntries=10000;
  extern char *optarg;
  bool findAgain = false;
  bool findAfter = false;
  
  char c;
  while ((c = getopt(argc, argv, "fFn:")) != EOF)
  {
    switch(c)
    {
    case 'f':	findAfter = true;
      break;
    case 'F':	findAgain = true;
      break;
    case 'n':	numEntries = atoi(optarg);
      break;
    default:
      std::cerr << "unknown option\n";
      return 1;
    }
  }

  for (int i=0; i<8; ++i)
  {
    if (findAfter)
    {
      if (findAgain)
	test<true,true>(numEntries);
      else
	test<true,false>(numEntries);
    }
    else
    {
      if (findAgain)
	test<false,true>(numEntries);
      else
	test<false,false>(numEntries);
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
