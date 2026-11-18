
#ifndef TABLE_H
#define TABLE_H

#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

// RecordType must have an integer field named key.
template <typename RecordType>
class Table
{
public:
    using HashingFunction =
        std::function<void(int, bool&, std::size_t)>;

private:
    std::vector<std::optional<RecordType>> slots_;
    std::size_t count_ = 0;

    // The probing function reports its chosen slot here.
    std::size_t lastIndex_ = npos;

    static constexpr std::size_t npos =
        static_cast<std::size_t>(-1);

    std::size_t baseIndex(int key) const
    {
        const auto m = static_cast<int>(slots_.size());
        return static_cast<std::size_t>((key % m + m) % m);
    }

    std::size_t secondStep(int key) const
    {
        const int remainder = (key % 7 + 7) % 7;
        return static_cast<std::size_t>(7 - remainder);
    }

    template <typename IndexFunction>
    void probe(int key, bool& found,
               std::size_t maxProbes, IndexFunction indexFunction)
    {
        found = false;
        lastIndex_ = npos;

        const std::size_t limit =
            std::min(maxProbes, slots_.size());

        for (std::size_t i = 0; i < limit; ++i)
        {
            const std::size_t index = indexFunction(i);

            if (!slots_[index].has_value())
            {
                // Empty position available for insertion.
                lastIndex_ = index;
                return;
            }

            if (slots_[index]->key == key)
            {
                // Existing record found.
                found = true;
                lastIndex_ = index;
                return;
            }
        }

        // No usable position in this probe sequence.
    }

public:
    explicit Table(std::size_t capacity = 11)
        : slots_(capacity)
    {
        if (capacity == 0)
            throw std::invalid_argument(
                "Table capacity must be positive");
    }

    std::size_t size() const
    {
        return count_;
    }

    std::size_t capacity() const
    {
        return slots_.size();
    }

    bool isFull() const
    {
        return count_ == slots_.size();
    }

    // Original strategy: linear probing.
    void findIndex(int key, bool& found, std::size_t maxProbes)
    {
        const std::size_t start = baseIndex(key);
        const std::size_t m = slots_.size();

        probe(key, found, maxProbes,
              [=](std::size_t i)
              {
                  return (start + i) % m;
              });
    }

    // Second strategy: quadratic probing.
    void quadraticProbe(int key, bool& found,
                        std::size_t maxProbes)
    {
        const std::size_t start = baseIndex(key);
        const std::size_t m = slots_.size();

        probe(key, found, maxProbes,
              [=](std::size_t i)
              {
                  return (start + i * i) % m;
              });
    }

    // Third strategy: double hashing.
    void secondHash(int key, bool& found,
                    std::size_t maxProbes)
    {
        const std::size_t start = baseIndex(key);
        const std::size_t step = secondStep(key);
        const std::size_t m = slots_.size();

        probe(key, found, maxProbes,
              [=](std::size_t i)
              {
                  return (start + i * step) % m;
              });
    }

    // The default callback invokes the original findIndex.
    void find(int key, bool& found, RecordType& result,
              HashingFunction hashingFunction = {})
    {
        if (!hashingFunction)
        {
            hashingFunction = [this](
                int k, bool& f, std::size_t limit)
            {
                findIndex(k, f, limit);
            };
        }

        hashingFunction(key, found, slots_.size());

        if (found)
            result = *slots_[lastIndex_];
    }

    // Insertion uses the same probing strategy as lookup.
    void insert(const RecordType& record,
                HashingFunction hashingFunction = {})
    {
        if (!hashingFunction)
        {
            hashingFunction = [this](
                int k, bool& f, std::size_t limit)
            {
                findIndex(k, f, limit);
            };
        }

        bool found = false;
        hashingFunction(record.key, found, slots_.size());

        if (lastIndex_ == npos)
            throw std::overflow_error(
                "No available slot in probe sequence");

        if (found)
        {
            // Update an existing key.
            slots_[lastIndex_] = record;
        }
        else
        {
            slots_[lastIndex_] = record;
            ++count_;
        }
    }

    // Display occupied positions for collision testing.
    std::vector<int> occupiedKeys() const
    {
        std::vector<int> result;

        for (const auto& slot : slots_)
        {
            if (slot)
                result.push_back(slot->key);
        }

        return result;
    }
};

#endif
