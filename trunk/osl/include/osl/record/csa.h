#ifndef _CSA_H
#define _CSA_H

#include "osl/record/record.h"
#include "osl/stl/string.h"
#include <iosfwd>
namespace osl
{
  namespace record
  {
    struct CsaIOError;

    /** CSA形式の定義 http://www.computer-shogi.org/wcsc12/record.html */
    class ICsaRecordStream : public IRecordStream{
    private:
      std::istream& is;
      SimpleState state;
      RecordVisitor rv;
    public:
      ICsaRecordStream(std::istream& is);
      virtual ~ICsaRecordStream();

      /** @throw CsaIOError */
      virtual void load(Record*);
      SimpleState getState() const { return state;}
    };

    class CsaFile{
    private:
      Record rec;
    public:
      CsaFile(string fileName);
      Record const& getRecord() const;
      SimpleState const& getInitialState() const;
    };

    Move csaStrToMove(const string& s,const SimpleState& st);
    Player csaCharToPlayer(char c);
    Position csaStrToPos(const string& s);
    Ptype csaStrToPtype(const string& s);
  } // namespace record
  using record::CsaFile;
} // namespace osl
#endif /* _CSA_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
