#include <iostream>
#include <osl/simpleState.h>
#include <osl/applyMove.h>
#include <osl/stl/vector.h>
#include <osl/record/openingBook.h>
#include <osl/record/compactBoard.h>
#include "openingBookConverter.h"

int
OpeningBookConverter::readInt(std::ifstream& ifs)
{
  int ret=0;
  char cs[4];
  ifs.read(cs,4);
  for (int i=0;i<4;i++) {
    ret = (ret<<8)|(cs[i]&255);
  }
  return ret;
}

OpeningBookConverter::OpeningBookConverter(const char *filename)
{
  std::ifstream ifs(filename);
  int nStates = readInt(ifs);
  states.reserve(nStates);
  for (int i = 0 ; i < nStates; i++)
  {
    int blackWin = readInt(ifs);
    int whiteWin = readInt(ifs);
    int nMove = readInt(ifs);
    int index = readInt(ifs);
    states.push_back(OBState(index, nMove, blackWin, whiteWin));
  }
  while (true)
  {
    osl::Move move=static_cast<osl::Move>(readInt(ifs));
    int stateIndex=readInt(ifs);
    if (!ifs)
      break;
    moves.push_back(osl::record::opening::OBMove(move,stateIndex));
  }
}

void
OpeningBookConverter::writeInt(std::ofstream& ofs, int n)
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
OpeningBookConverter::write(const char* filename)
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
  for (osl::vector<osl::record::opening::OBMove>::const_iterator it = moves.begin();
       it != moves.end(); ++it)
  {
    writeInt(ofs, static_cast<int>(it->getMove()));
    writeInt(ofs, it->getStateIndex());
  }
}

void
OpeningBookConverter::writeInNewFormat(std::ofstream& ofs)
{
  int weights[moves.size()];
  writeInt(ofs, 1);		// version number
  writeInt(ofs, states.size());
  writeInt(ofs, moves.size());
  writeInt(ofs, 0);		// Start state index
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
      const osl::record::opening::OBMove& move = moves[i + it->getOBMoveIndex()];
      const OBState& state = states[move.getStateIndex()];
      if (osl::getPlayer(move.getMove()) == osl::BLACK)
	raw_weight.push_back((double) state.getBlackWinCount()
			     / (state.getBlackWinCount() +
				state.getWhiteWinCount()));
      else
	raw_weight.push_back((double) state.getWhiteWinCount()
			     / (state.getBlackWinCount() +
				state.getWhiteWinCount()));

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
  for (osl::vector<osl::record::opening::OBMove>::const_iterator it = moves.begin();
       it != moves.end(); ++it, ++i)
  {
    osl::record::opening::OMove om(it->getMove());
    writeInt(ofs, static_cast<int>(om));
    writeInt(ofs, it->getStateIndex());
    writeInt(ofs, weights[i]);
  }
}

void
OpeningBookConverter::writeInNewFormat(const char* filename)
{
  std::ofstream ofs(filename);
  writeInNewFormat(ofs);
}

void
OpeningBookConverter::writeInNewEditFormat(const char* filename)
{
  std::ofstream ofs(filename);
  writeInNewFormat(ofs);
  osl::SimpleState simpleStates[states.size()];
  bool visited[states.size()];
  osl::vector<int> toTraceIndex;

  for (unsigned int i = 0; i < states.size(); i++)
    visited[i] = false;

  assert(states.size() >= 1);

  // First entry is assmed to be the start state.
  toTraceIndex.push_back(0);
  simpleStates[0] = osl::SimpleState(osl::HIRATE);
  visited[0] = true;

  while (!toTraceIndex.empty())
  {
    const int index = toTraceIndex.back();
    toTraceIndex.pop_back();
    const OBState& s = states.at(index);
    const int moveIndex = s.getOBMoveIndex();
    for (int i = 0; i < s.getNOBMove(); i++)
    {
      const osl::record::opening::OBMove& m = moves.at(moveIndex + i);
      const int nextState = m.getStateIndex();
      if (!visited[nextState])
      {
	toTraceIndex.push_back(nextState);
	osl::SimpleState newState(simpleStates[index]);
	osl::ApplyMoveOfTurn::doMove(newState, m.getMove());
	simpleStates[nextState] = newState;
	visited[nextState] = true;
      }
    }
  }
  for (unsigned int i = 0; i < states.size(); i++)
  {
    osl::record::CompactBoard board(simpleStates[i]);
    ofs << board;
  }
}
