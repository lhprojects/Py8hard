#-------------------------------
#  Makefile for py8_PS_and_Hidronize
#-------------------------------

# Compiler and flags
CXX      = c++
CXXFLAGS = -O2 -std=c++11

# Default target (without HepMC3)
all: Py8hard

#--------------------------------
# Build without HepMC3
#--------------------------------
Py8hard1: src/Pyhard.cpp
	$(CXX) $(CXXFLAGS) -I$(PYTHIA8)/include \
		-L$(PYTHIA8)/lib -lpythia8 -ldl -Wl,-rpath,$(PYTHIA8)/lib\
		-o $@ $<

HEPMC3_LIB=$(shell HepMC3-config --libdir)
HEPMC3_INC=$(shell HepMC3-config --includedir)

#--------------------------------
# Build with HepMC3 output support
#--------------------------------
Py8hard: src/Pyhard.cpp
	$(CXX) $(CXXFLAGS) -DWITH_HEPMC3 \
		-I$(PYTHIA8)/include -I$(HEPMC3_INC) \
		-L$(PYTHIA8)/lib -L$(HEPMC3_LIB) -Wl,-rpath,$(PYTHIA8)/lib -Wl,-rpath,$(HEPMC3_LIB)\
		-lpythia8 -lHepMC3 -ldl \
		-o $@ $<

#--------------------------------
# Utilities
#--------------------------------
clean:
	rm -f Py8hard Py8hard

.PHONY: all clean

