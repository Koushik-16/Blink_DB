/**
 * @file bloom_filter.cpp
 * @brief Implementation of the Bloom Filter.
 */

 #include "bloom_filter.h"

 /**
  * @brief Constructor for the BloomFilter class.
  *
  * Initializes the hash functions vector with a predefined number of hash functions.
  */
 BloomFilter::BloomFilter() {
     hashFunctions.resize(NUM_HASH_FUNCTIONS);
 }
 
 /**
  * @brief Inserts a key into the Bloom Filter.
  *
  * This function applies multiple hash functions to the key and sets the corresponding
  * bits in the bit array.
  *
  * @param key The key to be inserted into the Bloom Filter.
  */
 void BloomFilter::insert(const std::string &key) {
     for (int i = 0; i < NUM_HASH_FUNCTIONS; ++i) {
         size_t hash = hashFunctions[i](key) % BLOOM_FILTER_SIZE;
         bitArray.set(hash);
     }
 }
 
 /**
  * @brief Checks if a key is possibly in the Bloom Filter.
  *
  * This function applies multiple hash functions to the key and checks the corresponding
  * bits in the bit array. If all bits are set, the key is possibly present; otherwise,
  * it is definitely not present.
  *
  * @param key The key to be checked.
  * @return true If the key is possibly in the Bloom Filter.
  * @return false If the key is definitely not in the Bloom Filter.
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
 