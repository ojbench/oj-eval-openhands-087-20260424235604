CXX := g++
CXXFLAGS := -O2 -std=c++17 -pipe -s
LDFLAGS :=

all: code

code: main.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f code main.o
