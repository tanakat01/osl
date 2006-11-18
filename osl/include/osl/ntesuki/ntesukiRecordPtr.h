#ifndef _NTESUKI_RECORD_PTR_H
#define _NTESUKI_RECORD_PTR_H

namespace osl
{
  namespace ntesuki
  {
    class NtesukiRecord;
    /* Smart Pointer
     *  (from http://www.parashift.com/c++-faq-lite/freestore-mgmt.html#faq-16.22)
     */
    class NtesukiRecordPtr
    {
      NtesukiRecord* record;    // record is never NULL
    public:
      NtesukiRecord* operator->()
      {
	return record;
      }

      NtesukiRecord& operator*()
      {
	return *record;
      }

      NtesukiRecordPtr(NtesukiRecord* p)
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
	NtesukiRecord* const old = record;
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
