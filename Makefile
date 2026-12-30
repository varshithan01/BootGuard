CXXFLAGS=-std=c++17 -Wall -Wextra
all: bootguard
bootguard: main.cpp core.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@ -lcrypto
test: test.cpp core.hpp
	$(CXX) $(CXXFLAGS) test.cpp -o run_tests -lcrypto && ./run_tests
