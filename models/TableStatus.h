#ifndef TABLESTATUS_H
#define TABLESTATUS_H

// Table occupancy shared by the Waiter, Order and Payment modules
const int TABLE_COUNT = 10;

struct TableStatus {
    bool occupied[TABLE_COUNT + 1];   // index 0 unused

    TableStatus() {
        for (int i = 0; i <= TABLE_COUNT; i++) occupied[i] = false;
    }
};

#endif
