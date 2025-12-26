#include "storage_engine.h"
#include <fstream>
#include <iostream>
#include <cstring>

/**
 * @brief Constructor for the StorageEngine class.
 * Initializes the cache size, memory-mapped file, and loads data from a file.
 */
StorageEngine::StorageEngine()
{
    initialize_cache_size();
    initialize_mmap();
    load_from_file();
}

/**
 * @brief Destructor for the StorageEngine class.
 * Cleans up resources by unmapping the memory-mapped file and closing the file descriptor.
 */
StorageEngine::~StorageEngine()
{
    munmap(mmap_data, MMAP_SIZE);
    close(mmap_fd);
}

/**
 * @brief Initializes the cache size dynamically based on available system memory.
 * Calculates the cache size as 50% of total RAM divided by the average entry size.
 */
void StorageEngine::initialize_cache_size()
{
    size_t total_ram = sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGE_SIZE);
    size_t allowed_memory = total_ram * 0.5;
    size_t avg_entry_size = 128;
    CACHE_SIZE = allowed_memory / avg_entry_size;
    std::cout << "Dynamic Cache Size: " << CACHE_SIZE << " entries" << std::endl;
}

/**
 * @brief Initializes the memory-mapped file for persistent storage.
 * Creates or opens the file, sets its size, and maps it into memory.
 * Exits the program if memory mapping fails.
 */
void StorageEngine::initialize_mmap()
{
    mmap_fd = open(MMAP_FILE, O_RDWR | O_CREAT, 0666);
    ftruncate(mmap_fd, MMAP_SIZE);
    mmap_data = (char *)mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, mmap_fd, 0);
    mmap_offset = 0;
    if (mmap_data == MAP_FAILED)
    {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }
}

/**
 * @brief Updates the Least Recently Used (LRU) list for a given key.
 * Moves the key to the front of the LRU list or adds it if it doesn't exist.
 * @param key The key to be touched.
 */
void StorageEngine::touch_key(const std::string &key)
{
    if (key_pos.find(key) != key_pos.end())
    {
        lru_keys.erase(key_pos[key]);
    }
    lru_keys.push_front(key);
    key_pos[key] = lru_keys.begin();
}

/**
 * @brief Evicts entries from the cache if it exceeds the allowed size.
 * Removes the least recently used entries and stores them in the memory-mapped file.
 */
void StorageEngine::evict_if_needed()
{
    while (lru_keys.size() >= CACHE_SIZE)
    {
        std::string oldest_key = lru_keys.back();
        std::string oldest_value = data.search(oldest_key);
        lru_keys.pop_back();
        if (data.erase(oldest_key))
        {
            key_pos.erase(oldest_key);
            store_in_mmap(oldest_key, oldest_value);
        }
    }
}

/**
 * @brief Stores a key-value pair in the memory-mapped file.
 * Writes the key and value as a single entry in the mapped memory.
 * @param key The key to store.
 * @param value The value to store.
 */
void StorageEngine::store_in_mmap(const std::string &key, const std::string &value)
{
    if (mmap_offset + key.size() + value.size() + 2 >= MMAP_SIZE)
    {
        std::cerr << "mmap storage full!" << std::endl;
        return;
    }
    std::string entry = key + "=" + value + "\n";
    memcpy(mmap_data + mmap_offset, entry.c_str(), entry.size());
    mmap_offset += entry.size();
}

/**
 * @brief Retrieves a value from the memory-mapped file for a given key.
 * Searches the mapped memory for the key and returns the associated value.
 * @param key The key to search for.
 * @return The value associated with the key, or "NULL" if not found.
 */
std::string StorageEngine::retrieve_from_mmap(const std::string &key)
{
    char *ptr = mmap_data;
    while (ptr < mmap_data + mmap_offset)
    {
        std::string line;
        while (*ptr != '\n' && ptr < mmap_data + mmap_offset)
        {
            line += *ptr++;
        }
        ptr++;
        size_t pos = line.find('=');
        if (pos != std::string::npos)
        {
            std::string stored_key = line.substr(0, pos);
            std::string stored_value = line.substr(pos + 1);
            if (stored_key == key)
            {
                return stored_value;
            }
        }
    }
    return "NULL";
}

/**
 * @brief Sets a key-value pair in the storage engine.
 * Evicts entries if needed, inserts the key-value pair into the cache, and updates the Bloom filter.
 * @param key The key to set.
 * @param value The value to set.
 */
void StorageEngine::set(const std::string &key, const std::string &value)
{
    evict_if_needed();
    data.insert(key, value);
    touch_key(key);
    filter.insert(key);
}

/**
 * @brief Retrieves a value for a given key from the storage engine.
 * Checks the Bloom filter and cache first, then falls back to the memory-mapped file.
 * @param key The key to retrieve.
 * @return The value associated with the key, or "NULL" if not found.
 */
std::string StorageEngine::get(const std::string &key)
{
    if (!filter.possiblyContains(key))
    {
        return retrieve_from_mmap(key);
    }
    std::string value = data.search(key);
    if (value != "NULL")
    {
        touch_key(key);
        return value;
    }
    return retrieve_from_mmap(key);
}

/**
 * @brief Deletes a key-value pair from the storage engine.
 * Removes the key from the cache and updates the LRU list.
 * @param key The key to delete.
 * @return True if the key was deleted, false otherwise.
 */
bool StorageEngine::del(const std::string &key)
{
    if (data.erase(key))
    {
        lru_keys.erase(key_pos[key]);
        key_pos.erase(key);
        return true;
    }
    return false;
}

/**
 * @brief Saves all key-value pairs from the cache to a file.
 * Writes the entries to a text file in a key-value format.
 */
void StorageEngine::save_to_file()
{
    std::ofstream outfile("database.txt");
    if (!outfile.is_open())
        return;

    std::vector<std::pair<std::string, std::string>> entries = data.get_all_entries();
    for (const auto &pair : entries)
    {
        outfile << pair.first << " " << pair.second << "\n";
    }
    outfile.close();
}

/**
 * @brief Loads key-value pairs from a file into the cache.
 * Reads the entries from a text file and inserts them into the cache.
 */
void StorageEngine::load_from_file()
{
    std::ifstream infile("database.txt");
    if (!infile.is_open())
        return;

    std::string key, value;
    while (infile >> key >> value)
    {
        if (data.search(key) == "NULL")
        {
            data.insert(key, value);
            touch_key(key);
        }
    }
    infile.close();
}