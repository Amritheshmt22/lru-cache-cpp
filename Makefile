CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

test: build/test_lru
	./build/test_lru

demo: build/demo
	./build/demo

build/test_lru: tests/test_lru.cpp include/lru_cache.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ tests/test_lru.cpp

build/demo: examples/demo.cpp include/lru_cache.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ examples/demo.cpp

clean:
	rm -rf build

.PHONY: test demo clean
