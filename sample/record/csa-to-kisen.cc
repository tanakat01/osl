#include "osl/apply_move/applyMove.h"
#include "osl/state/numEffectState.h"
#include "osl/record/kisen.h"
#include "osl/record/csaRecord.h"

#include <iostream>
#include <fstream>

void usage (const char *program_name)
{
  std::cerr << "Usage: " << program_name << " CSAFILE KISENFILE"
	    << std::endl;
  exit(1);
}

void convert(const char*csa_filename, const char *kisen_filename)
{
  osl::record::csa::CsaFile csa(csa_filename);
  std::ofstream ofs(kisen_filename);
  osl::record::OKisenStream ks(ofs);

  osl::record::Record record = csa.getRecord();
  ks.save(&record);
}

int main(int argc, char **argv)
{
  if (argc != 3)
    usage(argv[0]);

  convert(argv[1], argv[2]);

  return 0;
}
