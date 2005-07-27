#ifndef _NTESUKI_RECORD_PTR_H
#define _NTESUKI_RECORD_PTR_H

namespace osl
{
  namespace ntesuki
  {
    class PdNtesukiRecord;
    /* Smart Pointer
     *  (from http://www.parashift.com/c++-faq-lite/freestore-mgmt.html#faq-16.22)
     */
    class NtesukiRecordPtr
    {
      PdNtesukiRecord* record;    // record is never NULL
    public:
      PdNtesukiRecord* operator->()
      {
	return record;
      }

      PdNtesukiRecord& operator*()
      {
	return *record;
      }

      NtesukiRecordPtr(PdNtesukiRecord* p)
      : record(p)
      {
	++record->ref_count;
      }  // p must not be NULL

      ~NtesukiRecordPtr()
      {
	--record->ref_count;
      }

      NtesukiRecordPtr(const NtesukiRecordPtr& p)
      : record(p.record)
      {
	++record->ref_count;
      }

      NtesukiRecordPtr& operator= (const NtesukiRecordPtr& p)
      {
	PdNtesukiRecord* const old = record;
	record = p.record;
	++record->ref_count;
	--old->ref_count;
	return *this;
      }
    };
  }// ntesuki
}//osl
#endif /* __NTESUKI_RECORD_PTR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
