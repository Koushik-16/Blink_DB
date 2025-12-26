


/**
 * @file storage_engine.cpp
 * @brief Implementation of the StorageEngine class for managing key-value storage.
 */

 #include "storage_engine.h"
 #include <fstream>
 #include <iostream>
 #include <cstring>
 
 /**
  * @brief Constructs a StorageEngine object, initializes cache size, memory mapping, and loads data.
  */
 StorageEngine::StorageEngine() {
     initialize_cache_size();
     initialize_mmap();
     load_from_file();
 }
 
 /**
  * @brief Destroys the StorageEngine object, unmapping memory and closing file descriptors.
  */
 StorageEngine::~StorageEngine() {
     munmap(mmap_data, MMAP_SIZE);
     close(mmap_fd);
 }
 
 /**
  * @brief Initializes the cache size based on available system memory.
  */
 void StorageEngine::initialize_cache_size() {
     size_t total_ram = sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGE_SIZE);
     size_t allowed_memory = total_ram * 0.3;
     size_t avg_entry_size = 128;
     CACHE_SIZE = allowed_memory / avg_entry_size;
     std::cout << "Dynamic Cache Size: " << CACHE_SIZE << " entries" << std::endl;
 }
 
 /**
  * @brief Initializes memory-mapped file for persistent storage.
  */
 void StorageEngine::initialize_mmap() {
     mmap_fd = open(MMAP_FILE, O_RDWR | O_CREAT, 0666);
     ftruncate(mmap_fd, MMAP_SIZE);
     mmap_data = (char *)mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, mmap_fd, 0);
     mmap_offset = 0;
     if (mmap_data == MAP_FAILED) {
         perror("mmap failed");
         exit(EXIT_FAILURE);
     }
 }
 
 /**
  * @brief Moves the accessed key to the front of the LRU cache.
  * @param key The key to be touched.
  */
 void StorageEngine::touch_key(const std::string &key) {
     if (key_pos.find(key) != key_pos.end()) {
         lru_keys.erase(key_pos[key]);
     }
     lru_keys.push_front(key);
     key_pos[key] = lru_keys.begin();
 }
 
 /**
  * @brief Evicts least recently used items if cache exceeds limit.
  */
 void StorageEngine::evict_if_needed() {
     while (lru_keys.size() >= CACHE_SIZE) {
         std::string oldest_key = lru_keys.back();
         std::string oldest_value = data.search(oldest_key);
         lru_keys.pop_back();
         if (data.erase(oldest_key)) {
             key_pos.erase(oldest_key);
             store_in_mmap(oldest_key, oldest_value);
         }
     }
 }
 
 /**
  * @brief Stores a key-value pair into memory-mapped storage.
  * @param key The key to store.
  * @param value The value to store.
  */
 void StorageEngine::store_in_mmap(const std::string &key, const std::string &value) {
     if (mmap_offset + key.size() + value.size() + 2 >= MMAP_SIZE) {
         std::cerr << "mmap storage full!" << std::endl;
         return;
     }
     std::string entry = key + "=" + value + "\n";
     memcpy(mmap_data + mmap_offset, entry.c_str(), entry.size());
     mmap_offset += entry.size();
 }
 
 /**
  * @brief Retrieves a value from memory-mapped storage.
  * @param key The key to retrieve.
  * @return The associated value, or "NULL" if not found.
  */
 std::string StorageEngine::retrieve_from_mmap(const std::string &key) {
     char *ptr = mmap_data;
     while (ptr < mmap_data + mmap_offset) {
         std::string line;
         while (*ptr != '\n' && ptr < mmap_data + mmap_offset) {
             line += *ptr++;
         }
         ptr++;
         size_t pos = line.find('=');
         if (pos != std::string::npos) {
             std::string stored_key = line.substr(0, pos);
             std::string stored_value = line.substr(pos + 1);
             if (stored_key == key) {
                 return stored_value;
             }
         }
     }
     return "NULL";
 }
 
 /**
  * @brief Inserts a key-value pair into the storage engine.
  * @param key The key to insert.
  * @param value The value to insert.
  */
 void StorageEngine::set(const std::string &key, const std::string &value) {
     evict_if_needed();
     data.insert(key, value);
     touch_key(key);
     filter.insert(key);
 }
 
 /**
  * @brief Retrieves a value associated with a key.
  * @param key The key to retrieve.
  * @return The associated value, or "NULL" if not found.
  */
 std::string StorageEngine::get(const std::string &key) {
     if (!filter.possiblyContains(key)) {
         return retrieve_from_mmap(key);
     }
     std::string value = data.search(key);
     if (value != "NULL") {
         touch_key(key);
         return value;
     }
     return retrieve_from_mmap(key);
 }
 
 /**
  * @brief Deletes a key-value pair from the storage.
  * @param key The key to delete.
  * @return True if deletion was successful, false otherwise.
  */
 bool StorageEngine::del(const std::string &key) {
     if (data.erase(key)) {
         lru_keys.erase(key_pos[key]);
         key_pos.erase(key);
         return true;
     }
     return false;
 }
 
 /**
  * @brief Saves the storage data to a file.
  */
 void StorageEngine::save_to_file() {
     std::ofstream outfile("database.txt");
     if (!outfile.is_open())
         return;
 
     std::vector<std::pair<std::string, std::string>> entries = data.get_all_entries();
     for (const auto &pair : entries) {
         outfile << pair.first << " " << pair.second << "\n";
     }
     outfile.close();
 }
 
 /**
  * @brief Loads storage data from a file.
  */
 void StorageEngine::load_from_file() {
     std::ifstream infile("database.txt");
     if (!infile.is_open())
         return;
 
     std::string key, value;
     while (infile >> key >> value) {
         if (data.search(key) == "NULL") {
             data.insert(key, value);
             touch_key(key);
         }
     }
     infile.close();
 }
 