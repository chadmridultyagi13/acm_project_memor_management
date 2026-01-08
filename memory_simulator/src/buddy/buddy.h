    #ifndef BUDDY_H
    #define BUDDY_H

    #include <map>
    #include <list>

    struct BuddyBlock {
        int start;
        int size;
        int id;
    };

    void buddy_init(int size);
    bool buddy_malloc(int req_size, int& out_id);
    bool buddy_free_by_id(int id);
    void buddy_dump();

    #endif
