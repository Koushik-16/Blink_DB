#include "bloom_filter.h"

/**
 * @brief Constructor for the BloomFilter class.
 * 
 * Initializes the Bloom filter by resizing the hash functions vector
 * to the predefined number of hash functions.
 */
BloomFilter::BloomFilter() {
    hashFunctions.resize(NUM_HASH_FUNCTIONS);
}

/**
 * @brief Inserts a key into the Bloom filter.
 * 
 * This function hashes the given key using multiple hash functions and sets
 * the corresponding bits in the bit array to indicate the presence of the key.
 * 
 * @param key The key to insert into the Bloom filter.
 */
void BloomFilter::insert(const std::string &key) {
    for (int i = 0; i < NUM_HASH_FUNCTIONS; ++i) {
        size_t hash = hashFunctions[i](key) % BLOOM_FILTER_SIZE;
        bitArray.set(hash);
    }
}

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
bool BloomFilter::possiblyContains(const std::string &key) {
    for (int i = 0; i < NUM_HASH_FUNCTIONS; ++i) {
        size_t hash = hashFunctions[i](key) % BLOOM_FILTER_SIZE;
        if (!bitArray.test(hash)) {
            return false;
        }
    }
    return true;
}