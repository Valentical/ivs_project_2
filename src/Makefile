# IVS Project 2 - Makefile
# Run from the src/ directory

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDLIBS   = -lgtest -lgtest_main -pthread

# Calculator executable name
EXECUTABLE = calculator
# Test executable name
TEST_BIN   = run_tests
# Profiling executable name
STDDEV_BIN = stddev
# Qt source directory
QT_SRC     = calculator-app
# Qt build directory
QT_BUILD   = $(QT_SRC)/build
# qmake binary
QMAKE      = qmake6

.PHONY: all pack clean test run doc stddev help qt run-qt

# Default target - builds calculator and profiling program
all: $(EXECUTABLE) $(STDDEV_BIN) qt

# Build the calculator
$(EXECUTABLE): calc.cpp matlib.cpp matlib.h
	$(CXX) $(CXXFLAGS) -o $@ calc.cpp matlib.cpp $(LDLIBS)

# Build the profiling program
$(STDDEV_BIN): profiling.cpp matlib.cpp matlib.h
	$(CXX) $(CXXFLAGS) -o $@ profiling.cpp matlib.cpp

# Run the stddev profiling program - reads numbers from stdin
# Usage: make stddev
#        make stddev INPUT=data.txt
stddev: $(STDDEV_BIN)
ifdef INPUT
	./$(STDDEV_BIN) < $(INPUT)
else
	./$(STDDEV_BIN)
endif

# Build and run math library tests
test: matlib.cpp matlib.h
	$(CXX) $(CXXFLAGS) -o $(TEST_BIN) ../tests/tdd_tests.cpp matlib.cpp $(LDLIBS)
	./$(TEST_BIN)

# Run the terminal calculator
run: $(EXECUTABLE)
	./$(EXECUTABLE)

# Build Qt GUI calculator
qt: $(QT_SRC)/calculator.pro
	mkdir -p $(QT_BUILD)
	cd $(QT_BUILD) && $(QMAKE) ../calculator.pro && $(MAKE)

# Run the Qt GUI calculator
run-qt: qt
	./$(QT_BUILD)/calculator

# Generate documentation
doc:
	doxygen Doxyfile

# Pack the project for submission
pack:
	cd .. && zip -r xsvecji00_xmanass00_xpekarm00_xbinami00.zip src/ tests/ Makefile README.md

# Remove generated files
clean:
	rm -f *.o $(EXECUTABLE) $(TEST_BIN) $(STDDEV_BIN)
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
	@echo "  make all     - build calculator and profiling program"
	@echo "  make test    - build and run math library tests"
	@echo "  make run     - run the terminal calculator"
	@echo "  make run-qt  - run the Qt GUI calculator"
	@echo "  make qt      - build Qt GUI calculator"
	@echo "  make doc     - generate documentation (Doxygen)"
	@echo "  make stddev  - run the profiling program"
	@echo "  make pack    - pack the project for submission"
	@echo "  make clean   - remove generated files"