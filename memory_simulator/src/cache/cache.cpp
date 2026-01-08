#include "cache.h"
#include <iostream>

using namespace std;

Cache::Cache(int cache_size, int block_size, int associativity)
    : cache_size(cache_size),
      block_size(block_size),
      associativity(associativity),
      hits(0),
      misses(0) {

    int num_lines = cache_size / block_size;
    num_sets = num_lines / associativity;

    sets.resize(num_sets);

    for (auto &set : sets) {
        set.lines.resize(associativity);
        for (auto &line : set.lines) {
            line.valid = false;
            line.tag = -1;
        }
    }

    cout << "Cache initialized: "
         << num_sets << " sets, "
         << associativity << "-way, block size "
         << block_size << " bytes\n";
}

bool Cache::access(int address) {
    int block = address / block_size;
    int index = block % num_sets;
    int tag = block / num_sets;

    CacheSet &set = sets[index];

    for (auto &line : set.lines) {
        if (line.valid && line.tag == tag) {
            hits++;
            return true;
        }
    }

    misses++;
    return false;
}

void Cache::insert(int address) {
    int block = address / block_size;
    int index = block % num_sets;
    int tag = block / num_sets;

    CacheSet &set = sets[index];

    // Empty line exists
    for (int i = 0; i < associativity; i++) {
        if (!set.lines[i].valid) {
            set.lines[i] = {true, tag};
            set.fifo.push(i);
            return;
        }
    }

    // FIFO eviction
    int evict = set.fifo.front();
    set.fifo.pop();

    set.lines[evict] = {true, tag};
    set.fifo.push(evict);
}

void Cache::dump() const {
    for (int i = 0; i < num_sets; i++) {
        cout << "Set " << i << ": ";
        for (auto &line : sets[i].lines) {
            if (line.valid)
                cout << "[T=" << line.tag << "] ";
            else
                cout << "[ ] ";
        }
        cout << "\n";
    }
}

void Cache::stats(const string& name) const {
    cout << name << " Hits: " << hits << "\n";
    cout << name << " Misses: " << misses << "\n";

    int total = hits + misses;
    if (total)
        cout << name << " Hit Rate: "
             << (double)hits / total * 100 << "%\n";
}

int Cache::get_hits() const { return hits; }
int Cache::get_misses() const { return misses; }
