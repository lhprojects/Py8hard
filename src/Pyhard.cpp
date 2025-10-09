// py8_PS_and_Hidronize.cpp
#include "Pythia8/Pythia.h"
#include <fstream>
#include <iostream>
#include <string>

#ifdef WITH_HEPMC3
  #include "Pythia8Plugins/HepMC3.h"
#endif

int main(int argc, char* argv[]) {
  if (argc < 3) {
    std::cerr << "Usage: py8hard <input.lhe(.gz)> <output>\n";
    return 1;
  }
  std::string inFile  = argv[1];
  std::string outFile = argv[2];

  std::vector<std::string> options;
  for(int i = 3; i < argc; ++i) {
    options.push_back(argv[i]);
  }
  // Set up PYTHIA
  Pythia8::Pythia pythia;

  // Read LHE input from WHIZARD.
  pythia.readString("Beams:frameType = 4");
  pythia.readString("Beams:LHEF = " + inFile);


  pythia.readString("25:m0 = 125.0");

  // You said LHE already includes ISR.
  // Avoid double counting:
  pythia.readString("PartonLevel:ISR = off");                 // no QCD ISR
  pythia.readString("SpaceShower:QEDshowerByL = off");        // no QED ISR from leptons

  // Keep QCD FSR + hadronization.
  // (These are on by default; setting explicitly for clarity.)
  pythia.readString("PartonLevel:FSR = on");
  pythia.readString("HadronLevel:Hadronize = on");

  for(auto opt : options) {
    pythia.readString(opt);
  }
  // Initialize
  if (!pythia.init()) {
    std::cerr << "PYTHIA init failed.\n";
    return 2;
  }

#ifdef WITH_HEPMC3
  // HepMC3 writer
  HepMC3::WriterAsciiHepMC2 hepmcOutput(outFile);
  HepMC3::Pythia8ToHepMC3 toHepMC;
    while(true) {
        if(!pythia.next()) {
            if (pythia.info.atEndOfFile()) break;
    
            pythia.event.list();
            continue;
        }


        // to hepmc
        HepMC3::GenEvent hepmcEvent;
        toHepMC.fill_next_event(pythia, &hepmcEvent);

        hepmcOutput.write_event(hepmcEvent);
    }

    hepmcOutput.close();

    pythia.stat();
    return 0;

#endif

  // Print run statistics
  pythia.stat();
  return 0;
}

