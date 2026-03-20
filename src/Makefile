CXX = c++
CXXFLAGS = -std=c++17 -Wall

.PHONY: demo run

# Demo
demo: ../demo/demo.cpp
	$(CXX) $(CXXFLAGS) -o ../demo/demo_run ../demo/demo.cpp

run: demo
	../demo/demo_run