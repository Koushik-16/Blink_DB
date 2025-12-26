#include "skip_list.h"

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
SkipListNode::SkipListNode(std::string key, std::string value, int level) : key(key), value(value) {
    forward = new SkipListNode *[level + 1];
    for (int i = 0; i <= level; ++i)
        forward[i] = nullptr;
}

/**
 * @brief Constructor for the SkipList class.
 * 
 * Initializes an empty skip list with a head node and sets the initial level to 0.
 */
SkipList::SkipList() {
    level = 0;
    head = new SkipListNode("", "", MAX_LEVEL);
}

/**
 * @brief Generates a random level for a new node.
 * 
 * Uses a probabilistic approach to determine the level of a new node.
 * The level increases with a 50% probability until the maximum level is reached.
 * 
 * @return The randomly generated level.
 */
int SkipList::randomLevel() {
    int lvl = 0;
    while (rand() % 2 && lvl < MAX_LEVEL)
        lvl++;
    return lvl;
}

/**
 * @brief Inserts a key-value pair into the skip list.
 * 
 * If the key already exists, its value is updated. Otherwise, a new node is created
 * and inserted at the appropriate position in the skip list.
 * 
 * @param key The key to insert.
 * @param value The value associated with the key.
 */
void SkipList::insert(const std::string &key, const std::string &value) {
    SkipListNode *update[MAX_LEVEL + 1];
    SkipListNode *current = head;
    for (int i = level; i >= 0; --i) {
        while (current->forward[i] && current->forward[i]->key < key) {
            current = current->forward[i];
        }
        update[i] = current;
    }
    current = current->forward[0];
    if (current && current->key == key) {
        current->value = value;
    } else {
        int newLevel = randomLevel();
        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; ++i) {
                update[i] = head;
            }
            level = newLevel;
        }
        SkipListNode *newNode = new SkipListNode(key, value, newLevel);
        for (int i = 0; i <= newLevel; ++i) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }
}

/**
 * @brief Searches for a key in the skip list.
 * 
 * Traverses the skip list to find the node with the given key.
 * 
 * @param key The key to search for.
 * @return The value associated with the key, or "NULL" if the key is not found.
 */
std::string SkipList::search(const std::string &key) {
    SkipListNode *current = head;
    for (int i = level; i >= 0; --i) {
        while (current->forward[i] && current->forward[i]->key < key) {
            current = current->forward[i];
        }
    }
    current = current->forward[0];
    return (current && current->key == key) ? current->value : "NULL";
}

/**
 * @brief Deletes a key-value pair from the skip list.
 * 
 * Removes the node with the given key from the skip list, if it exists.
 * 
 * @param key The key to delete.
 * @return True if the key was deleted, false if the key was not found.
 */
bool SkipList::erase(const std::string &key) {
    SkipListNode *update[MAX_LEVEL + 1];
    SkipListNode *current = head;
    for (int i = level; i >= 0; --i) {
        while (current->forward[i] && current->forward[i]->key < key) {
            current = current->forward[i];
        }
        update[i] = current;
    }
    current = current->forward[0];
    if (!current || current->key != key)
        return false;
    for (int i = 0; i <= level; ++i) {
        if (update[i]->forward[i] != current)
            break;
        update[i]->forward[i] = current->forward[i];
    }
    delete current;
    while (level > 0 && head->forward[level] == nullptr) {
        level--;
    }
    return true;
}

/**
 * @brief Retrieves all key-value pairs in the skip list.
 * 
 * Traverses the skip list and collects all key-value pairs in a vector.
 * 
 * @return A vector of key-value pairs stored in the skip list.
 */
std::vector<std::pair<std::string, std::string>> SkipList::get_all_entries() {
    std::vector<std::pair<std::string, std::string>> result;
    SkipListNode *current = head->forward[0];
    while (current) {
        result.push_back({current->key, current->value});
        current = current->forward[0];
    }
    return result;
}