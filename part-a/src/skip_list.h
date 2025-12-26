#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <string>
#include <vector>
#include <cstdlib>

#define MAX_LEVEL 4 ///< Maximum level for the skip list nodes.

/**
 * @class SkipListNode
 * @brief Represents a node in the skip list.
 */
class SkipListNode {
public:
    std::string key;  ///< Key stored in the node.
    std::string value; ///< Value associated with the key.
    SkipListNode **forward; ///< Array of forward pointers to other nodes.

    /**
     * @brief Constructs a new SkipListNode object.
     * @param key The key stored in the node.
     * @param value The value associated with the key.
     * @param level The level of the node in the skip list.
     */
    SkipListNode(std::string key, std::string value, int level);
};

/**
 * @class SkipList
 * @brief A data structure that allows fast search, insertion, and deletion operations.
 */
class SkipList {
private:
    int level; ///< Current maximum level of the skip list.
    SkipListNode *head; ///< Pointer to the head node of the skip list.

    /**
     * @brief Generates a random level for a new node.
     * @return A random level value.
     */
    int randomLevel();

public:
    /**
     * @brief Constructs a new SkipList object.
     */
    SkipList();

    /**
     * @brief Inserts a key-value pair into the skip list.
     * @param key The key to insert.
     * @param value The associated value.
     */
    void insert(const std::string &key, const std::string &value);

    /**
     * @brief Searches for a key in the skip list.
     * @param key The key to search for.
     * @return The associated value if found, otherwise "NULL".
     */
    std::string search(const std::string &key);

    /**
     * @brief Deletes a key from the skip list.
     * @param key The key to be deleted.
     * @return True if the key was successfully deleted, false otherwise.
     */
    bool erase(const std::string &key);

    /**
     * @brief Retrieves all entries from the skip list.
     * @return A vector of key-value pairs representing all entries in the skip list.
     */
    std::vector<std::pair<std::string, std::string>> get_all_entries();
};

#endif // SKIPLIST_H
