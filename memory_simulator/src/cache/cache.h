#ifndef CACHE_H
#define CACHE_H

#include <vector>
#include <queue>

struct CacheLine {
    bool valid;
    int tag;
};

struct CacheSet {
    std::vector<CacheLine> lines;
    std::queue<int> fifo;   // line indices
};

class Cache {
private:
    int cache_size;
    int block_size;
    int associativity;
    int num_sets;

    std::vector<CacheSet> sets;

    int hits;
    int misses;

public:
    Cache(int cache_size, int block_size, int associativity);

    bool access(int address);   // true = hit
    void insert(int address);

    void dump() const;
    void stats(const std::string& name) const;

    int get_hits() const;
    int get_misses() const;
};

#endif
