#ifndef _KISEN_H
#define _KISEN_H

#include "osl/record/record.h"
#include "osl/position.h"
#include "osl/misc/carray.h"
#include <string>
#include <iosfwd>
#include <fstream>
namespace osl
{
  namespace record
  {
    class KisenUtils{
    public:
      static Position convertPosition( int pos );
      static Move convertMove( SimpleState const& state,int c0,int c1 );
    };

    class IKisenStream : public IRecordStream{
    private:
      CArray<unsigned char, 512> cbuf;
      SimpleState state;
      RecordVisitor rv;
    public:
      IKisenStream(char const readbuf[]) : state(HIRATE) {
	std::copy(&readbuf[0],&readbuf[512],&cbuf[0]);
      }
      SimpleState getState() const { return state;}
      virtual void load(Record*);
      virtual ~IKisenStream(){};
    };

    class KisenFile{
    private:
      std::ifstream ifs;
      size_t numberOfGames;
      SimpleState const initialState;
    public:
      static const size_t maxMoves=256;
      explicit KisenFile(const std::string& fileName);
      size_t size() const{ return numberOfGames; }
      SimpleState const& getInitialState() const{ return initialState; }
      const vector<Move> getMoves(size_t index);
    };
  } // namespace record
  using record::KisenFile;
} // namespace osl
#endif // _KISEN_H 
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
