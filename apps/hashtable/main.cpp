
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Table.h"

struct Record
{
    int key = 0;
    std::string value;
};

using HashTable = Table<Record>;

void testLinear()
{
    HashTable table(11);

    table.insert({0, "Zero"});
    table.insert({11, "Eleven"});
    table.insert({22, "Twenty-two"});

    bool found = false;
    Record result;

    table.find(22, found, result);

    assert(found);
    assert(result.value == "Twenty-two");
    assert(table.size() == 3);

    // Verify absent key.
    table.find(33, found, result);
    assert(!found);

    // Fill the remaining positions.
    for (int key = 1; key <= 8; ++key)
        table.insert({key, "Filled"});

    assert(table.isFull());

    bool overflow = false;

    try
    {
        table.insert({99, "Extra"});
    }
    catch (const std::overflow_error&)
    {
        overflow = true;
    }

    assert(overflow);
    std::cout << "Linear probing tests passed!\n";
}

void testQuadratic()
{
    HashTable table(11);

    auto quadratic = [&table](
        int key, bool& found, std::size_t limit)
    {
        table.quadraticProbe(key, found, limit);
    };

    table.insert({0, "Zero"}, quadratic);
    table.insert({11, "Eleven"}, quadratic);
    table.insert({22, "Twenty-two"}, quadratic);

    bool found = false;
    Record result;

    table.find(22, found, result, quadratic);

    assert(found);
    assert(result.value == "Twenty-two");
    assert(table.size() == 3);

    table.find(33, found, result, quadratic);
    assert(!found);

    // Test exhausted quadratic probe sequence.
    HashTable collisions(11);

    auto collisionProbe = [&collisions](
        int key, bool& f, std::size_t limit)
    {
        collisions.quadraticProbe(key, f, limit);
    };

    bool exhausted = false;

    for (int i = 0; i < 12; ++i)
    {
        try
        {
            collisions.insert(
                {i * 11, "Collision"}, collisionProbe);
        }
        catch (const std::overflow_error&)
        {
            exhausted = true;
            break;
        }
    }

    // Quadratic probing can exhaust its sequence
    // even while other table slots remain empty.
    assert(exhausted);
    assert(collisions.size() < collisions.capacity());

    std::cout << "Quadratic probing tests passed!\n";
}

void testDoubleHash()
{
    HashTable table(11);

    auto doubleHash = [&table](
        int key, bool& found, std::size_t limit)
    {
        table.secondHash(key, found, limit);
    };

    table.insert({0, "Zero"}, doubleHash);
    table.insert({11, "Eleven"}, doubleHash);
    table.insert({22, "Twenty-two"}, doubleHash);

    bool found = false;
    Record result;

    table.find(22, found, result, doubleHash);

    assert(found);
    assert(result.value == "Twenty-two");

    table.find(33, found, result, doubleHash);
    assert(!found);

    // Use keys that begin in different slots
    // to fill a prime-sized table.
    for (int key = 1; key <= 8; ++key)
        table.insert({key, "Filled"}, doubleHash);

    assert(table.isFull());

    bool overflow = false;

    try
    {
        table.insert({99, "Extra"}, doubleHash);
    }
    catch (const std::overflow_error&)
    {
        overflow = true;
    }

    assert(overflow);

    std::cout << "Double hashing tests passed!\n";
}

int main()
{
    testLinear();
    testQuadratic();
    testDoubleHash();

    std::cout << "\nAll hash table tests passed!\n";
    return 0;
}
