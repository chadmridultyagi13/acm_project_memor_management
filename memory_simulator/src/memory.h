#ifndef MEMORY_H
#define MEMORY_H

#include <list>

/* ================= BLOCK STRUCT ================= */

struct Block {
    int start;   // starting address
    int size;    // size in bytes
    bool free;   // free or allocated
    int id;      // block id
};

/* ================= ALLOCATOR TYPE ================= */

enum AllocStrategy {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT,
    BUDDY
};

/* ================= GLOBALS ================= */

extern std::list<Block> memory;
extern int total_memory;
extern int next_id;
extern AllocStrategy current_strategy;

/* ================= INTERFACE ================= */

void init_memory(int size);
void dump_memory();

bool malloc_block(int size);
bool malloc_first_fit(int req_size);
bool malloc_best_fit(int req_size);
bool malloc_worst_fit(int req_size);

bool free_block(int id);

void print_stats();

#endif
