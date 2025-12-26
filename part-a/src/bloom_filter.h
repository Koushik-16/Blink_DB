#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

#include <bitset>
#include <vector>
#include <functional>
#include <string>

#define BLOOM_FILTER_SIZE 10000  ///< Size of the Bloom filter bit array.
#define NUM_HASH_FUNCTIONS 5      ///< Number of hash functions used.

/**
 * @class BloomFilter
 * @brief A probabilistic data structure for set membership testing with a small false positive rate.
 */
class BloomFilter {
private:
    std::bitset<BLOOM_FILTER_SIZE> bitArray; ///< Bit array representing the Bloom filter.
    std::vector<std::hash<std::string>> hashFunctions; ///< Vector of hash functions.

public:
    /**
     * @brief Constructs a BloomFilter object.
     */
    BloomFilter();

    /**
     * @brief Inserts a key into the Bloom filter.
     * @param key The key to be inserted.
     */
    void insert(const std::string &key);

    /**
     * @brief Checks if a key is possibly present in the Bloom filter.
     * @param key The key to be checked.
     * @return True if the key might be present, false if it is definitely not present.
     */
    bool possiblyContains(const std::string &key);
};

#endif // BLOOM_FILTER_H
