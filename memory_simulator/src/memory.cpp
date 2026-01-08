#include <iostream>
#include <iomanip>
#include <algorithm>
#include <climits>
#include "memory.h"
#include "buddy/buddy.h"

using namespace std;

list<Block> memory;
int total_memory = 0;
int total_alloc_requests = 0;
int successful_allocs = 0;
int next_id = 1;
AllocStrategy current_strategy = FIRST_FIT;

/* ================= INIT ================= */

void init_memory(int size) {
    memory.clear();
    total_memory = size;
    next_id = 1;
    total_alloc_requests = 0;
    successful_allocs = 0;

    if (current_strategy == BUDDY) {
        buddy_init(size);
        return;
    }

    memory.push_back({0, size, true, -1});
    cout << "Memory initialized with size " << size << " bytes\n";
}

/* ================= DUMP ================= */

void dump_memory() {
    if (current_strategy == BUDDY) {
        buddy_dump();
        return;
    }

    cout << hex << setfill('0');
    for (auto& b : memory) {
        cout << "[0x" << setw(4) << b.start
             << " - 0x" << setw(4) << (b.start + b.size - 1)
             << "] ";

        if (b.free)
            cout << "FREE\n";
        else
            cout << "USED (id=" << b.id
                 << ", size=" << dec << b.size << ")\n";
    }
    cout << dec << setfill(' ');
}

/* ================= MALLOC HELPERS ================= */
static bool alloc_from_block(std::list<Block>::iterator it, int req) {
    int addr = it->start;

    if (it->size == req) {
        it->free = false;
        it->id = next_id++;
    } else {
        Block used{it->start, req, false, next_id++};
        Block rem{it->start + req, it->size - req, true, -1};

        it = memory.erase(it);
        it = memory.insert(it, rem);
        memory.insert(it, used);
    }

    successful_allocs++;
    cout << "Allocated block id=" << (next_id - 1)
         << " at address=0x" << hex << addr << dec << "\n";
    return true;
}


/* ================= FIRST FIT ================= */

bool malloc_first_fit(int size) {
    for (auto it = memory.begin(); it != memory.end(); ++it)
        if (it->free && it->size >= size)
            return alloc_from_block(it, size);

    cout << "Allocation failed\n";
    return false;
}

/* ================= BEST FIT ================= */

bool malloc_best_fit(int size) {
    auto best = memory.end();
    int best_sz = INT_MAX;

    for (auto it = memory.begin(); it != memory.end(); ++it)
        if (it->free && it->size >= size && it->size < best_sz)
            best = it, best_sz = it->size;

    if (best == memory.end()) {
        cout << "Allocation failed\n";
        return false;
    }
    return alloc_from_block(best, size);
}

/* ================= WORST FIT ================= */

bool malloc_worst_fit(int size) {
    auto worst = memory.end();
    int worst_sz = -1;

    for (auto it = memory.begin(); it != memory.end(); ++it)
        if (it->free && it->size >= size && it->size > worst_sz)
            worst = it, worst_sz = it->size;

    if (worst == memory.end()) {
        cout << "Allocation failed\n";
        return false;
    }
    return alloc_from_block(worst, size);
}

/* ================= GENERIC MALLOC ================= */

bool malloc_block(int size) {
    total_alloc_requests++;

    if (current_strategy == BUDDY) {
        int id;
        bool ok = buddy_malloc(size, id);
        if (ok) successful_allocs++;
        return ok;
    }

    if (size <= 0 || size > total_memory) {
        cout << "Invalid allocation size\n";
        return false;
    }

    if (current_strategy == FIRST_FIT) return malloc_first_fit(size);
    if (current_strategy == BEST_FIT)  return malloc_best_fit(size);
    return malloc_worst_fit(size);
}

/* ================= FREE ================= */

bool free_block(int id) {
    if (current_strategy == BUDDY)
        return buddy_free_by_id(id);

    for (auto it = memory.begin(); it != memory.end(); ++it) {
        if (it->id == id && !it->free) {
            it->free = true;
            it->id = -1;

            if (it != memory.begin()) {
                auto prev = it; --prev;
                if (prev->free) {
                    prev->size += it->size;
                    it = memory.erase(it);
                    it = prev;
                }
            }

            auto nxt = it; ++nxt;
            if (nxt != memory.end() && nxt->free) {
                it->size += nxt->size;
                memory.erase(nxt);
            }

            cout << "Block " << id << " freed and merged\n";
            return true;
        }
    }

    cout << "Invalid block id\n";
    return false;
}

/* ================= STATS ================= */

void print_stats() {
    if (current_strategy == BUDDY) {
        cout << "Stats not supported for Buddy allocator\n";
        return;
    }

    int used = 0, free_mem = 0, largest_free = 0;

    for (auto& b : memory) {
        if (b.free) {
            free_mem += b.size;
            largest_free = max(largest_free, b.size);
        } else {
            used += b.size;
        }
    }

    double ext_frag = free_mem ? 1.0 - (double)largest_free / free_mem : 0.0;

    cout << "Total memory: " << total_memory << "\n";
    cout << "Used memory: " << used << "\n";
    cout << "Free memory: " << free_mem << "\n";
    cout << "External fragmentation: " << ext_frag * 100 << "%\n";
    cout << "Internal fragmentation: 0\n";
    cout << "Memory utilization: " << (double)used / total_memory * 100 << "%\n";
    cout << "Allocation success rate: "
         << (double)successful_allocs / total_alloc_requests * 100 << "%\n";
}
