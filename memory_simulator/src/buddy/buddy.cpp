#include <iostream>
#include <map>
#include <list>
#include <algorithm>
#include "buddy.h"

using namespace std;

static map<int, list<BuddyBlock>> free_lists;
static map<int, BuddyBlock> allocated;
static int memory_size = 0;
static int next_id = 1;

static int next_pow2(int x) {
    int p = 1;
    while (p < x) p <<= 1;
    return p;
}

void buddy_init(int size) {
    free_lists.clear();
    allocated.clear();
    memory_size = size;
    next_id = 1;
    free_lists[size].push_back({0, size, -1});
}

bool buddy_malloc(int req, int& out_id) {
    int size = next_pow2(req);
    int cur = size;

    while (cur <= memory_size && free_lists[cur].empty())
        cur <<= 1;

    if (cur > memory_size) return false;

    while (cur > size) {
        auto b = free_lists[cur].front();
        free_lists[cur].pop_front();
        cur >>= 1;
        free_lists[cur].push_back({b.start, cur, -1});
        free_lists[cur].push_back({b.start + cur, cur, -1});
    }

    auto blk = free_lists[size].front();
    free_lists[size].pop_front();

    blk.id = next_id++;
    allocated[blk.id] = blk;
    out_id = blk.id;

    cout << "Buddy allocated id=" << blk.id
         << " addr=0x" << hex << blk.start << dec << "\n";
    return true;
}

bool buddy_free_by_id(int id) {
    if (!allocated.count(id)) return false;

    auto blk = allocated[id];
    allocated.erase(id);

    int addr = blk.start;
    int size = blk.size;

    while (size < memory_size) {
        int buddy = addr ^ size;
        auto& list = free_lists[size];

        auto it = find_if(list.begin(), list.end(),
            [&](auto& b){ return b.start == buddy; });

        if (it == list.end()) break;

        addr = min(addr, buddy);
        list.erase(it);
        size <<= 1;
    }

    free_lists[size].push_back({addr, size, -1});
    return true;
}

void buddy_dump() {
    for (auto& [sz, lst] : free_lists) {
        cout << "Size " << sz << ": ";
        for (auto& b : lst)
            cout << "[0x" << hex << b.start << dec << "] ";
        cout << "\n";
    }
}
