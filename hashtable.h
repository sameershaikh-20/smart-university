#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <utility>
using namespace std;

// Forward declaration - we tell compiler Student struct exists
// (actual definition is in structures.h)
struct Student;

// Hash Table - stores students by their ID
// we can find any student in O(1) time on average
// uses open addressing (linear probing) to handle collisions
//
// Key concepts for viva:
//   - Hash function: maps key to index (key % capacity)
//   - Collision: two keys hash to same index
//   - Linear probing: if slot occupied, try next slot, then next...
//   - Load factor: size/capacity (higher = more collisions)
//   - Best load factor: 0.5 to 0.75
//
// Why O(1) average: direct index access, few collisions
// Why O(n) worst: all keys collide, probe entire table
class HashTable {
private:
    // each slot stores (key = studentId, value = pointer to Student)
    // first = -1 means the slot is empty
    vector<pair<int, Student*>> table;
    int capacity;   // total slots in table
    int size;       // how many students stored right now
    int collisions; // count of collisions happened

    // hash function: simple modulo
    // takes student ID and maps it to an index
    int hash(int key) {
        return key % capacity;
    }

public:
    // constructor - create table with given capacity (default 100)
    HashTable(int cap = 100) : capacity(cap), size(0), collisions(0) {
        table.resize(capacity, {-1, nullptr});
    }

    // insert a student into the table
    // uses linear probing if slot is already taken
    void insert(int key, Student* student) {
        int index = hash(key);
        int probes = 0; // how many steps we took to find empty slot

        // keep looking for next empty slot if current one is occupied
        while (table[index].first != -1 && table[index].first != key) {
            index = (index + 1) % capacity;
            probes++;
            if (probes == capacity) return; // table is completely full
        }

        if (probes > 0)
            collisions += probes;

        if (table[index].first == -1)
            size++;

        table[index] = {key, student};
    }

    // search for a student by their ID - O(1) average, O(n) worst case
    Student* search(int key) {
        int index = hash(key);
        int start = index;

        while (table[index].first != -1) {
            if (table[index].first == key)
                return table[index].second;
            index = (index + 1) % capacity;
            if (index == start) break; // came back to start, not found
        }
        return nullptr;
    }

    // remove a student from the table by their ID
    void remove(int key) {
        int index = hash(key);
        int start = index;

        while (table[index].first != -1) {
            if (table[index].first == key) {
                table[index] = {-1, nullptr};
                size--;
                return;
            }
            index = (index + 1) % capacity;
            if (index == start) return;
        }
    }

    // helper functions to check table stats
    int getSize() { return size; }
    int getCollisions() { return collisions; }

    // load factor tells us how full the table is
    // higher load factor = more collisions
    double loadFactor() {
        return (double)size / capacity;
    }
};

#endif
