#ifndef _RANDOM_H
#define _RANDOM_H
namespace osl
{
  unsigned int random();
  template<typename T>
  struct Random;
  template<>
  struct Random<unsigned int>{
    static unsigned int getVal(){
      return random();
    }
  };
  template<>
  struct Random<unsigned long long>{
    static unsigned long long getVal(){
      return (static_cast<unsigned long long>(random())<<32ull)|
	static_cast<unsigned long long>(random());
    }
  };
}
#endif /* _RANDOM_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
