#ifndef _PIECE_MASK_H
#define _PIECE_MASK_H
#include <stdint.h>
#include "osl/config.h"
#include "osl/carray.h"
#include "osl/mask.h"
namespace osl{

#ifdef FAST_INT64
  inline int numToIndex(int num){ return 0; }
  inline int numToOffset(int num){ return num; }
#else
  inline int numToIndex(int num){ return num>>5; }
  inline int numToOffset(int num){ return num&31; }
#endif
  inline mask_t numToMask(int num){ 
    return static_cast<mask_t>(static_cast<mask_int_t>(1)<<numToOffset(num)); 
  }
  class PieceMask{
    // private:
#ifdef FAST_INT64
    mask_t mask;
#else
    CArray<mask_t,2> mask;
#endif
  public:
    explicit PieceMask(){
      clearAll();
    }
#ifdef FAST_INT64
    explicit PieceMask(mask_t const& m):mask(m){
    }
    mask_t& getMask(int index){
      return mask;
    }
    const mask_t& getMask(int index) const{
      return mask;
    }
    void clearAll(){
      mask=static_cast<mask_t>(0uLL);
    }
    void setAll(){
      mask=static_cast<mask_t>(0xffffffffffuLL);
    }
    bool isEmpty() const{ 
      return mask==static_cast<mask_t>(0uLL);
    }
    bool hasMultipleBit() const{
      if(isEmpty()) return false;
      return ::hasMultipleBit(mask);
    }
#else
    explicit PieceMask(mask_t const& m1,mask_t const& m2){
      mask[0]=m1; mask[1]=m2;
    }
    mask_t& getMask(int index){
      return mask[index];
    }
    const mask_t& getMask(int index) const{
      return mask[index];
    }
    void clearAll(){
      mask[0]=mask[1]=static_cast<mask_t>(0u);
    }
    void setAll(){
      mask[0]=static_cast<mask_t>(0xffffffffu); 
      mask[1]=static_cast<mask_t>(0xffu);
    }
    bool isEmpty() const{  
      return (static_cast<mask_int_t>(mask[0])|
	      static_cast<mask_int_t>(mask[1]))==0u;
    }
    bool hasMultipleBit() const{
      if(isEmpty()) return false;
      if(mask[0]==static_cast<mask_t>(0u)) return ::hasMultipleBit(mask[1]);
      if(mask[1]==static_cast<mask_t>(0u)) return ::hasMultipleBit(mask[0]);
      return true;
    }
#endif
    void setMask(int index,mask_t val){
      getMask(index)=val;
    }
    mask_t& getMaskNum(int num){
      return getMask(numToIndex(num));
    }
    const mask_t& getMaskNum(int num) const{
      return getMask(numToIndex(num));
    }
    void xorMask(int index,mask_t val){
      getMask(index)^=val;
    }
    bool isSet(int num) const{
      return (getMaskNum(num)&numToMask(num))!=(mask_t)0;
    }
    void setNum(int num){
      getMaskNum(num)|=numToMask(num);
    }
    void setNum0(int num){
      getMaskNum(0)|=numToMask(num);
    }
    void setNum1(int num){
      getMaskNum(1)|=numToMask(num);
    }
    void xorNum(int num){
      getMaskNum(num)^=numToMask(num);
    }
    void xorNum0(int num){
      getMaskNum(0)^=numToMask(num);
    }
    void xorNum1(int num){
      getMaskNum(1)^=numToMask(num);
    }
    void clearNum(int num){
      getMaskNum(num)&= ~numToMask(num);
    }
#if 0
    void xorMask(int numIndex,int numMask){
      getMask(numIndex)^= numMask;
    }
#endif
  };
  bool operator==(const PieceMask &m1, const PieceMask &m2);
  PieceMask operator&(const PieceMask &m1, const PieceMask &m2);
  std::ostream& operator<<(std::ostream& os,PieceMask const& pieceMask);
}


#endif /* _PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
