# IVS Project 2 - Makefile
# Run from the src/ directory
# Author: Matouš Pekař (xpekarm00)

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDLIBS   = -lgtest -lgtest_main -pthread

# Test executable name
TEST_BIN   = run_tests
# Qt source directory
QT_SRC     = calculator-app
# Qt build directory
QT_BUILD   = $(QT_SRC)/build
# qmake binary
QMAKE      = qmake6

.PHONY: all pack clean test run doc stddev help

# Default target - builds and runs the Qt GUI calculator
all: $(QT_BUILD)/calculator
	./$(QT_BUILD)/calculator

# Build Qt GUI calculator
$(QT_BUILD)/calculator: $(QT_SRC)/calculator.pro
	mkdir -p $(QT_BUILD)
	cd $(QT_BUILD) && $(QMAKE) ../calculator.pro && $(MAKE)

# Run the Qt GUI calculator
run: $(QT_BUILD)/calculator
	./$(QT_BUILD)/calculator

# Build the profiling program
stddev: ../profiling/profiling.cpp matlib.cpp matlib.h
	$(CXX) $(CXXFLAGS) -o stddev ../profiling/profiling.cpp matlib.cpp

# Build and run math library tests
test: matlib.cpp matlib.h
	$(CXX) $(CXXFLAGS) -o $(TEST_BIN) ../tests/tdd_tests.cpp matlib.cpp $(LDLIBS)
	./$(TEST_BIN)

# Generate documentation
doc:
	doxygen Doxyfile

# Pack the project for submission
pack:
	cd .. && zip -r xsvecji00_xmanass00_xpekarm00_xbinami00.zip src/ tests/ profiling/ README.md

# Remove generated files
clean:
	rm -f $(TEST_BIN) stddev
	rm -rf $(QT_BUILD)
	rm -f $(QT_SRC)/*.o
	rm -f $(QT_SRC)/calculator
	rm -f $(QT_SRC)/moc_*.cpp $(QT_SRC)/moc_*.o
	rm -f $(QT_SRC)/qrc_*.cpp $(QT_SRC)/qrc_*.o
	rm -f $(QT_SRC)/moc_predefs.h
	rm -f $(QT_SRC)/Makefile $(QT_SRC)/Makefile.Debug $(QT_SRC)/Makefile.Release
	rm -f $(QT_SRC)/.qmake.stash

# Print usage information
help:
	@echo "Available targets:"
	@echo "  make all     - build and run Qt GUI calculator"
	@echo "  make run     - run the Qt GUI calculator"
	@echo "  make test    - build and run math library tests"
	@echo "  make doc     - generate documentation (Doxygen)"
	@echo "  make stddev  - build the profiling program"
	@echo "  make pack    - pack the project for submission"
	@echo "  make clean   - remove generated files"