/* mobilityTable.cc
 */
#include "osl/mobility/mobilityTable.h"
#include "osl/ptypeTable.h"
#include "osl/boardTable.h"

osl::mobility::MMXTable::MMXTable()
{
  for(int i=0;i<256;i++){
    for(int j=0;j<8;j++) content[i].uc[j]=i;
  }
}

osl::mobility::MMXTable osl::mobility::MMX_Table;

osl::mobility::MobilityTable::MobilityTable(osl::state::SimpleState const& state)
{
  for(int num=32;num<=39;num++){
    osl::Piece p=state.getPieceOf(num);
    if(!p.isOnBoard()) continue;
    int moveMask=Ptype_Table.getMoveMask(p.ptype());
    for(int i=0;i<8;i++){
      Direction d=static_cast<Direction>(i);
      if(p.owner()==WHITE) d=static_cast<Direction>(7-i);
      d=shortToLong(d);
      if((moveMask&dirToMask(d))==0) continue;
      Offset o=Board_Table.getOffsetForBlack(static_cast<Direction>(i));
      Position pos=p.position()+o;
      for(;state.getPieceAt(pos).isEmpty();pos+=o) ;
      if(state.getPieceAt(pos)==Piece::EDGE()) pos-=o;
      this->set(i,num,pos);
    }
  }
}

std::ostream& osl::mobility::operator<<(std::ostream& os,osl::mobility::MobilityContent const& mc)
{
  os << "[";
  for(int num=32;num<39;num++) os << mc[num] << ",";
  return os <<  mc[39] << "]";
}

std::ostream& osl::mobility::operator<<(std::ostream& os,osl::mobility::MobilityTable const& mt)
{
  os << "MobilityTable(\n";
  for(int i=0;i<8;i++){
    os << "  " << mt[i] << ",\n";
  }
  return os << ")" << std::endl;
}

bool osl::mobility::operator==(MobilityTable const& mt1, MobilityTable const& mt2)
{
  for(int i=0;i<8;i++){
    for(int num=32;num<=39;num++){
      if(mt1[i][num]!=mt2[i][num]) return false;
    }
  }
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
