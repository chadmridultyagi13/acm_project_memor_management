#include "multilevel_cache.h"
#include <iostream>

using namespace std;

static int memory_accesses = 0;

MultiLevelCache::MultiLevelCache(
    int l1_size, int l1_block, int l1_assoc,
    int l2_size, int l2_block, int l2_assoc) {

    l1 = new Cache(l1_size, l1_block, l1_assoc);
    l2 = new Cache(l2_size, l2_block, l2_assoc);
}

void MultiLevelCache::access(int address) {
    if (l1->access(address)) {
        cout << "L1 HIT\n";
        return;
    }

    cout << "L1 MISS → ";

    if (l2->access(address)) {
        cout << "L2 HIT\n";
        l1->insert(address);
        return;
    }

    cout << "L2 MISS → Memory Access\n";
    memory_accesses++;
    l2->insert(address);
    l1->insert(address);
}

void MultiLevelCache::dump() const {
    cout << "---- L1 Cache ----\n";
    l1->dump();
    cout << "---- L2 Cache ----\n";
    l2->dump();
}

void MultiLevelCache::stats() const {
    l1->stats("L1");
    l2->stats("L2");
    cout << "Main Memory Accesses: " << memory_accesses << "\n";
}
