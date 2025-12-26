/**
 * @file storage_engine.h
 * @brief Header file for the StorageEngine class.
 * 
 * This class implements a key-value storage engine using a Skip List for fast in-memory access,
 * a Bloom Filter for quick existence checks, and memory-mapped files for persistence.
 */

 #ifndef STORAGE_ENGINE_H
 #define STORAGE_ENGINE_H
 
 #include "skip_list.h"
 #include "bloom_filter.h"
 #include <list>
 #include <unordered_map>
 #include <string>
 #include <fcntl.h>
 #include <sys/mman.h>
 #include <unistd.h>
 
 #define MMAP_FILE "storage.mmap" ///< File used for memory-mapped storage.
 #define MMAP_SIZE 1048576  ///< Size of the memory-mapped file (1MB).
 
 /**
  * @class StorageEngine
  * @brief Implements a key-value storage engine with caching and persistence.
  */
 class StorageEngine {
 private:
     size_t CACHE_SIZE; ///< Maximum number of entries in the in-memory cache.
     SkipList data; ///< In-memory key-value store.
     BloomFilter filter; ///< Bloom filter for fast membership checks.
     std::list<std::string> lru_keys; ///< LRU list for cache eviction policy.
     std::unordered_map<std::string, std::list<std::string>::iterator> key_pos; ///< Map for fast key position tracking.
 
     int mmap_fd; ///< File descriptor for memory-mapped storage.
     char *mmap_data; ///< Pointer to memory-mapped data.
     size_t mmap_offset; ///< Current offset in the memory-mapped file.
 
     void evict_if_needed(); ///< Evicts the least recently used entries when the cache is full.
     void touch_key(const std::string &key); ///< Updates LRU position when a key is accessed.
     void initialize_cache_size(); ///< Initializes the cache size based on available memory.
     void initialize_mmap(); ///< Sets up memory-mapped storage.
     void store_in_mmap(const std::string &key, const std::string &value); ///< Stores a key-value pair in memory-mapped storage.
     std::string retrieve_from_mmap(const std::string &key); ///< Retrieves a value from memory-mapped storage.
 
 public:
     StorageEngine(); ///< Constructor to initialize the storage engine.
     ~StorageEngine(); ///< Destructor to clean up resources.
 
     void set(const std::string &key, const std::string &value); ///< Inserts or updates a key-value pair.
     std::string get(const std::string &key); ///< Retrieves a value given a key.
     bool del(const std::string &key); ///< Deletes a key-value pair.
     void save_to_file(); ///< Saves in-memory data to a file.
     void load_from_file(); ///< Loads data from a file into memory.
 };
 
 #endif // STORAGE_ENGINE_H