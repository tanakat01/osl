#ifndef _PTYPE_LIST_H
#define _PTYPE_LIST_H

#include "osl/ptype.h"
#include <iostream>
#include <boost/static_assert.hpp>
namespace osl{
  
  class NullPtype{
    typedef Ptype basePtype;
  public:
    static void show(std::ostream& os){
      os << "()";
    }
  };

  template<Ptype T,class U>
  // static assertでUが
  struct PtypeList{
    /** concept checkで書いた方が良いかも */
    BOOST_STATIC_ASSERT(sizeof(typename U::basePtype));
    /** check用 */
    typedef Ptype basePtype;
    static const Ptype value=T;
    typedef U Tail;
    static void show(std::ostream& os){
      os << "(" << value << " ";
      Tail::show(os);
      os << ")";
    }
  };

#define PTYPELIST_1(T1) PtypeList<T1,NullPtype>
#define PTYPELIST_2(T1,T2) PtypeList<T1,PTYPELIST_1(T2) >
#define PTYPELIST_3(T1,T2,T3) PtypeList<T1,PTYPELIST_2(T2,T3) >
#define PTYPELIST_4(T1,T2,T3,T4) PtypeList<T1,PTYPELIST_3(T2,T3,T4) >
#define PTYPELIST_5(T1,T2,T3,T4,T5) PtypeList<T1,PTYPELIST_4(T2,T3,T4,T5) >
#define PTYPELIST_6(T1,T2,T3,T4,T5,T6)\
  PtypeList<T1,PTYPELIST_5(T2,T3,T4,T5,T6) >
#define PTYPELIST_7(T1,T2,T3,T4,T5,T6,T7)\
 PtypeList<T1,PTYPELIST_6(T2,T3,T4,T5,T6,T7) >
#define PTYPELIST_8(T1,T2,T3,T4,T5,T6,T7,T8)\
 PtypeList<T1,PTYPELIST_7(T2,T3,T4,T5,T6,T7,T8) >
#define PTYPELIST_9(T1,T2,T3,T4,T5,T6,T7,T8,T9)\
 PtypeList<T1,PTYPELIST_8(T2,T3,T4,T5,T6,T7,T8,T9) >
#define PTYPELIST_10(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10)\
 PtypeList<T1,PTYPELIST_9(T2,T3,T4,T5,T6,T7,T8,T9,T10) >
#define PTYPELIST_11(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11)\
 PtypeList<T1,PTYPELIST_10(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11) >
#define PTYPELIST_12(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12)\
 PtypeList<T1,PTYPELIST_11(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12) >
#define PTYPELIST_13(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13)\
 PtypeList<T1,PTYPELIST_12(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13) >
#define PTYPELIST_14(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14)\
 PtypeList<T1,PTYPELIST_13(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14) >
#define PTYPELIST_15(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15)\
 PtypeList<T1,PTYPELIST_14(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15) >
#define PTYPELIST_16(T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16)\
 PtypeList<T1,PTYPELIST_15(T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16) >

  typedef PTYPELIST_16(PTYPE_EMPTY,PTYPE_EDGE,PPAWN,PLANCE,PKNIGHT,PSILVER,PBISHOP,PROOK,GOLD,KING,PAWN,LANCE,KNIGHT,SILVER,BISHOP,ROOK) PtypeListAll;



#if 0
  /**
   * 条件を満たすPtypeだけを残すfilter
   */
  template<class PTList,template<Ptype> class PtypeToBool> struct PtypeListFilter;

  template<template<Ptype> class PtypeToBool> 
  struct PtypeListFilter<NullPtype,PtypeToBool>{
    typedef NullPtype Result;
  };

  template<Ptype T,class U,bool isBasic,template<Ptype> class PtypeToBool>  struct PtypeListFilterSub;

  template<Ptype T,class U,template<Ptype> class PtypeToBool>
  struct PtypeListFilterSub<T,U,true,PtypeToBool>{
    typedef PtypeList<T,typename PtypeListFilter<U,PtypeToBool>::Result> Result;
  };
  
  template<Ptype T,class U,template<Ptype> class PtypeToBool>
  struct PtypeListFilterSub<T,U,false,PtypeToBool>{
    typedef typename PtypeListFilter<U,PtypeToBool>::Result Result;
  };

  template<Ptype T,class U,template<Ptype> class PtypeToBool >
  struct PtypeListFilter< PtypeList<T,U>,PtypeToBool>{
    typedef typename PtypeListFilterSub<T,U,PtypeToBool<T>::value,PtypeToBool>::Result Result;
  };
  
  /**
   * basicなものだけ 
   */
  template<Ptype T>
  struct CheckIsBasic{
    static const bool value=PtypeTraits<T>::isBasic;
  };
  
  typedef PtypeListFilter<PtypeListAll,CheckIsBasic>::Result PtypeListIsBasic;
#else
  /**
   * 条件を満たすPtypeだけを残すfilter
   */
  template<class PTList,class  PtypeToBool> struct PtypeListFilter;

  template<class  PtypeToBool> 
  struct PtypeListFilter<NullPtype,PtypeToBool>{
    typedef NullPtype Result;
  };

  template<Ptype T,class U,bool isBasic,class  PtypeToBool>  struct PtypeListFilterSub;

  template<Ptype T,class U,class  PtypeToBool>
  struct PtypeListFilterSub<T,U,true,PtypeToBool>{
    typedef PtypeList<T,typename PtypeListFilter<U,PtypeToBool>::Result> Result;
  };
  
  template<Ptype T,class U,class  PtypeToBool>
  struct PtypeListFilterSub<T,U,false,PtypeToBool>{
    typedef typename PtypeListFilter<U,PtypeToBool>::Result Result;
  };

  template<Ptype T,class U,class  PtypeToBool >
  struct PtypeListFilter< PtypeList<T,U>,PtypeToBool>{
    typedef typename PtypeListFilterSub<T,U,PtypeToBool::template Inner<T>::value,PtypeToBool>::Result Result;
  };
  
  /**
   * basicなものだけ 
   */
  struct CheckIsBasic{
    template<Ptype T>
    struct Inner{
      static const bool value=PtypeTraits<T>::isBasic;
    };
  };
  
  typedef PtypeListFilter<PtypeListAll,CheckIsBasic>::Result PtypeListIsBasic;
  /**
   * moveMaskを持つ
   */
  template<unsigned int moveMask>
  struct CheckHasMoveMask{
    template<Ptype T>
    struct Inner{
      static const bool value=(PtypeTraits<T>::moveMask & moveMask)!=0;
    };
  };

#endif

};

#endif /* _PTYPE_LIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

