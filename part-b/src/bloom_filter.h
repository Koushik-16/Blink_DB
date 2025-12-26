#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

#include <bitset>
#include <vector>
#include <functional>
#include <string>

#define BLOOM_FILTER_SIZE 10000 ///< The size of the Bloom filter's bit array.
#define NUM_HASH_FUNCTIONS 5    ///< The number of hash functions used in the Bloom filter.

/**
 * @class BloomFilter
 * @brief A probabilistic data structure for testing set membership.
 * 
 * The Bloom filter is a space-efficient data structure that supports insertions
 * and membership checks. It uses multiple hash functions to map keys to bits
 * in a fixed-size bit array. False positives are possible, but false negatives
 * are not.
 */
class BloomFilter {
private:
    std::bitset<BLOOM_FILTER_SIZE> bitArray; ///< The bit array representing the Bloom filter.
    std::vector<std::hash<std::string>> hashFunctions; ///< A vector of hash functions.

public:
    /**
     * @brief Constructor for the BloomFilter class.
     * 
     * Initializes the Bloom filter by resizing the hash functions vector
     * to the predefined number of hash functions.
     */
    BloomFilter();

    /**
     * @brief Inserts a key into the Bloom filter.
     * 
     * This function hashes the given key using multiple hash functions and sets
     * the corresponding bits in the bit array to indicate the presence of the key.
     * 
     * @param key The key to insert into the Bloom filter.
     */
    void insert(const std::string &key);

    /**
     * @brief Checks if a key is possibly in the Bloom filter.
     * 
     * This function hashes the given key using multiple hash functions and checks
     * the corresponding bits in the bit array. If all bits are set, the key is
     * possibly in the filter; otherwise, it is definitely not in the filter.
     * 
     * @param key The key to check for presence in the Bloom filter.
     * @return True if the key is possibly in the filter, false if it is definitely not.
     */
    bool possiblyContains(const std::string &key);
};

#endif