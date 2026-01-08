#ifndef MULTILEVEL_CACHE_H
#define MULTILEVEL_CACHE_H

#include "cache.h"

class MultiLevelCache {
private:
    Cache* l1;
    Cache* l2;

public:
    MultiLevelCache(int l1_size, int l1_block, int l1_assoc,
                    int l2_size, int l2_block, int l2_assoc);

    void access(int address);
    void dump() const;
    void stats() const;
};

#endif
