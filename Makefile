CXX      = g++
CXXFLAGS ?= -Wall -Wmaybe-uninitialized -pedantic -Werror -g -O0 -std=c++17
OUTFILES = compress uncompress

all: $(OUTFILES)

compress: compress.cpp Helper.cpp HCTree.cpp Helper.hpp HCTree.hpp
	$(CXX) $(CXXFLAGS) -o compress compress.cpp Helper.cpp HCTree.cpp

uncompress: uncompress.cpp Helper.cpp HCTree.cpp Helper.hpp HCTree.hpp
	$(CXX) $(CXXFLAGS) -o uncompress uncompress.cpp Helper.cpp HCTree.cpp

clean:
	rm -f $(OUTFILES) *.o

test: all
	echo -n "ABRACADABRA" > test_input.txt
	./compress test_input.txt test_compressed.bin
	./uncompress test_compressed.bin test_output.txt
	diff test_input.txt test_output.txt
	@echo "Test passed — files match."
