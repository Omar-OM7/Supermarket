CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRC = $(wildcard *.cpp)

supermarket: $(SRC) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o supermarket

clean:
	rm -f supermarket supermarket.exe
