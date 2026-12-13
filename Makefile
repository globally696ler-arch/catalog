CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: catalog

catalog: main.o Catalog.o
	$(CXX) $(CXXFLAGS) -o catalog main.o Catalog.o

main.o: main.cpp Catalog.h Product.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Catalog.o: Catalog.cpp Catalog.h Product.h
	$(CXX) $(CXXFLAGS) -c Catalog.cpp

clean:
	rm -f *.o catalog catalog.exe report.txt