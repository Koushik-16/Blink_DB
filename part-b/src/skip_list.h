#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <string>
#include <vector>
#include <cstdlib>

#define MAX_LEVEL 4 ///< The maximum level for nodes in the skip list.

/**
 * @class SkipListNode
 * @brief Represents a node in the skip list.
 * 
 * Each node contains a key-value pair and an array of forward pointers
 * to other nodes at different levels.
 */
class SkipListNode {
public:
    std::string key; ///< The key of the node.
    std::string value; ///< The value associated with the key.
    SkipListNode **forward; ///< Array of forward pointers to other nodes.

    /**
     * @brief Constructor for the SkipListNode class.
     * 
     * Initializes a skip list node with a given key, value, and level.
     * Allocates memory for the forward pointers and sets them to nullptr.
     * 
     * @param key The key of the node.
     * @param value The value associated with the key.
     * @param level The level of the node in the skip list.
     */
    SkipListNode(std::string key, std::string value, int level);
};

/**
 * @class SkipList
 * @brief A data structure that allows fast search, insertion, and deletion.
 * 
 * The skip list is a probabilistic data structure that maintains a sorted
 * list of elements and supports efficient operations by using multiple levels
 * of linked lists.
 */
class SkipList {
private:
    int level; ///< The current maximum level of the skip list.
    SkipListNode *head; ///< Pointer to the head node of the skip list.

    /**
     * @brief Generates a random level for a new node.
     * 
     * Uses a probabilistic approach to determine the level of a new node.
     * The level increases with a 50% probability until the maximum level is reached.
     * 
     * @return The randomly generated level.
     */
    int randomLevel();

public:
    /**
     * @brief Constructor for the SkipList class.
     * 
     * Initializes an empty skip list with a head node and sets the initial level to 0.
     */
    SkipList();

    /**
     * @brief Inserts a key-value pair into the skip list.
     * 
     * If the key already exists, its value is updated. Otherwise, a new node is created
     * and inserted at the appropriate position in the skip list.
     * 
     * @param key The key to insert.
     * @param value The value associated with the key.
     */
    void insert(const std::string &key, const std::string &value);

    /**
     * @brief Searches for a key in the skip list.
     * 
     * Traverses the skip list to find the node with the given key.
     * 
     * @param key The key to search for.
     * @return The value associated with the key, or "NULL" if the key is not found.
     */
    std::string search(const std::string &key);

    /**
     * @brief Deletes a key-value pair from the skip list.
     * 
     * Removes the node with the given key from the skip list, if it exists.
     * 
     * @param key The key to delete.
     * @return True if the key was deleted, false if the key was not found.
     */
    bool erase(const std::string &key);

    /**
     * @brief Retrieves all key-value pairs in the skip list.
     * 
     * Traverses the skip list and collects all key-value pairs in a vector.
     * 
     * @return A vector of key-value pairs stored in the skip list.
     */
    std::vector<std::pair<std::string, std::string>> get_all_entries();
};

#endif