#include "openingBookConverter.h"

int
OpeningBookReaderWriter::readInt(std::ifstream& ifs)
{
  int ret=0;
  char cs[4];
  ifs.read(cs,4);
  for (int i=0;i<4;i++) {
    ret = (ret<<8)|(cs[i]&255);
  }
  return ret;
}

OpeningBookReaderWriter::OpeningBookReaderWriter(const char *filename)
{
  std::ifstream ifs(filename);
  int nStates = readInt(ifs);
  states.reserve(nStates);
  for (int i = 0 ; i < nStates; i++)
  {
    int index = readInt(ifs);
    int nMove = readInt(ifs);
    int blackWin = readInt(ifs);
    int whiteWin = readInt(ifs);
    states.push_back(OBState(index, nMove, blackWin, whiteWin));
  }
  int count = 0;
  while (true)
  {
    osl::Move move=static_cast<osl::Move>(readInt(ifs));
    int stateIndex=readInt(ifs);
    if (!ifs)
      break;
    moves.push_back(osl::record::OBMove(move,stateIndex));
    count++;
  }
}

void
OpeningBookReaderWriter::writeInt(std::ofstream& ofs, int n)
{
  char buf[4];
  for (int i = 0; i < 4; i++)
  {
    // 誰か2項演算子の優先順位を...
    buf[i] = (n >> (8 * (4 - i - 1))) & 255;
  }
  ofs.write(buf, 4);
}

void
OpeningBookReaderWriter::write(const char* filename)
{
  std::ofstream ofs(filename);
  writeInt(ofs, states.size());
  for (osl::vector<OBState>::const_iterator it = states.begin();
       it != states.end(); ++it)
  {
    writeInt(ofs, it->getOBMoveIndex());
    writeInt(ofs, it->getNOBMove());
    writeInt(ofs, it->getBlackWinCount());
    writeInt(ofs, it->getWhiteWinCount());
  }
  for (osl::vector<osl::record::OBMove>::const_iterator it = moves.begin();
       it != moves.end(); ++it)
  {
    writeInt(ofs, static_cast<int>(it->getMove()));
    writeInt(ofs, it->getStateIndex());
  }
}

void
OpeningBookReaderWriter::writeInNewFormat(const char* filename)
{
  std::ofstream ofs(filename);
  osl::vector<int> weights;
  weights.reserve(moves.size());
  writeInt(ofs, states.size());
  writeInt(ofs, moves.size());
  for (osl::vector<OBState>::const_iterator it = states.begin();
       it != states.end(); ++it)
  {
    writeInt(ofs, it->getOBMoveIndex());
    writeInt(ofs, it->getNOBMove());
    osl::vector<double> raw_weight;
    double total_weight = 0;
    raw_weight.reserve(it->getNOBMove());
    for (int i = 0; i < it->getNOBMove(); i++)
    {
      const osl::record::OBMove& move = moves[i + it->getOBMoveIndex()];
      const OBState& state = states[move.getStateIndex()];
      raw_weight[i] = ((double) state.getBlackWinCount()
		       / state.getWhiteWinCount());
      total_weight += raw_weight[i];
    }
    for (int i = 0; i < it->getNOBMove(); i++)
    {
      weights[i + it->getOBMoveIndex()] = (int)(raw_weight[i] / total_weight
						* 10000);
    }
    // writeint(ofs, it->getBlackWinCount());
    // writeInt(ofs, it->getWhiteWinCount());
  }
  int i = 0;
  for (osl::vector<osl::record::OBMove>::const_iterator it = moves.begin();
       it != moves.end(); ++it, ++i)
  {
    writeInt(ofs, static_cast<int>(it->getMove()));
    writeInt(ofs, it->getStateIndex());
    writeInt(ofs, weights[i]);
  }
}
