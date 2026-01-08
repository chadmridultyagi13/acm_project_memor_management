CXX = g++
CXXFLAGS = -std=c++17 -Wall

SRC = src/main.cpp \
      src/memory.cpp \
      src/buddy/buddy.cpp \
      src/cache/cache.cpp \
	  src/cache/multilevel_cache.cpp

OUT = memsim

all: $(OUT)

$(OUT):
	$(CXX) $(CXXFLAGS) -o $(OUT) $(SRC)

clean:
	rm -f $(OUT)
