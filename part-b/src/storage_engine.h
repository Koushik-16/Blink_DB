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

#define MMAP_FILE "storage.mmap"
#define MMAP_SIZE 1048576 // 1MB storage

/**
 * @class StorageEngine
 * @brief A storage engine that combines an in-memory skip list, a bloom filter,
 *        and an LRU cache with memory-mapped file storage for efficient key-value storage.
 */
class StorageEngine
{
private:
    size_t CACHE_SIZE;                                                         ///< Maximum size of the in-memory cache.
    SkipList data;                                                             ///< In-memory skip list for fast key-value storage.
    BloomFilter filter;                                                        ///< Bloom filter for quick existence checks.
    std::list<std::string> lru_keys;                                           ///< List to maintain LRU order of keys.
    std::unordered_map<std::string, std::list<std::string>::iterator> key_pos; ///< Map to track positions of keys in the LRU list.

    int mmap_fd;        ///< File descriptor for the memory-mapped file.
    char *mmap_data;    ///< Pointer to the memory-mapped file data.
    size_t mmap_offset; ///< Current offset in the memory-mapped file.

    /**
     * @brief Evicts the least recently used key if the cache size exceeds the limit.
     */
    void evict_if_needed();

    /**
     * @brief Updates the LRU order for a given key.
     * @param key The key to touch.
     */
    void touch_key(const std::string &key);

    /**
     * @brief Initializes the cache size from a configuration or default value.
     */
    void initialize_cache_size();

    /**
     * @brief Initializes the memory-mapped file for persistent storage.
     */
    void initialize_mmap();

    /**
     * @brief Stores a key-value pair in the memory-mapped file.
     * @param key The key to store.
     * @param value The value to store.
     */
    void store_in_mmap(const std::string &key, const std::string &value);

    /**
     * @brief Retrieves a value associated with a key from the memory-mapped file.
     * @param key The key to retrieve.
     * @return The value associated with the key.
     */
    std::string retrieve_from_mmap(const std::string &key);

public:
    /**
     * @brief Constructor for the StorageEngine class.
     */
    StorageEngine();

    /**
     * @brief Destructor for the StorageEngine class.
     */
    ~StorageEngine();

    /**
     * @brief Sets a key-value pair in the storage engine.
     * @param key The key to set.
     * @param value The value to set.
     */
    void set(const std::string &key, const std::string &value);

    /**
     * @brief Retrieves the value associated with a key.
     * @param key The key to retrieve.
     * @return The value associated with the key.
     */
    std::string get(const std::string &key);

    /**
     * @brief Deletes a key-value pair from the storage engine.
     * @param key The key to delete.
     * @return True if the key was deleted, false otherwise.
     */
    bool del(const std::string &key);

    /**
     * @brief Saves the current state of the storage engine to a file.
     */
    void save_to_file();

    /**
     * @brief Loads the state of the storage engine from a file.
     */
    void load_from_file();
};

#endif
