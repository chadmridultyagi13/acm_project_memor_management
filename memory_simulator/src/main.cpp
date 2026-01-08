#include <iostream>
#include <string>
#include "memory.h"
#include "cache/multilevel_cache.h"

using namespace std;

/* ===== Global Multilevel Cache ===== */
MultiLevelCache* ml_cache = nullptr;

int main() {
    string cmd;

    while (cin >> cmd) {

        /* ===== MEMORY COMMANDS ===== */

        if (cmd == "init") {
            string mem;
            int size;
            cin >> mem >> size;          // init memory <size>
            init_memory(size);
        }

        else if (cmd == "dump") {
            string mem;
            cin >> mem;                  // dump memory
            dump_memory();
        }

        else if (cmd == "malloc") {
            int size;
            cin >> size;
            malloc_block(size);
        }

        else if (cmd == "free") {
            int id;
            cin >> id;
            free_block(id);
        }

        else if (cmd == "set") {
            string what, strategy;
            cin >> what >> strategy;     // set allocator <strategy>

            if (strategy == "first_fit")
                current_strategy = FIRST_FIT;
            else if (strategy == "best_fit")
                current_strategy = BEST_FIT;
            else if (strategy == "worst_fit")
                current_strategy = WORST_FIT;
            else if (strategy == "buddy")
                current_strategy = BUDDY;
            else {
                cout << "Unknown allocator\n";
                continue;
            }

            cout << "Allocator set to " << strategy << "\n";
        }

        else if (cmd == "stats") {
            print_stats();
        }

        /* ===== MULTILEVEL CACHE COMMANDS ===== */

        else if (cmd == "init_mlc") {
            int l1s, l1b, l1a, l2s, l2b, l2a;
            cin >> l1s >> l1b >> l1a >> l2s >> l2b >> l2a;

            delete ml_cache;
            ml_cache = new MultiLevelCache(
                l1s, l1b, l1a,
                l2s, l2b, l2a
            );
        }

        else if (cmd == "access") {
            int addr;
            cin >> addr;

            if (!ml_cache)
                cout << "Cache not initialized\n";
            else
                ml_cache->access(addr);
        }

        else if (cmd == "cache_dump") {
            if (ml_cache)
                ml_cache->dump();
        }

        else if (cmd == "cache_stats") {
            if (ml_cache)
                ml_cache->stats();
        }

        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}
