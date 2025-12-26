/**
 * @file skip_list.cpp
 * @brief Implementation of a Skip List data structure.
 */

 #include "skip_list.h"

 /**
  * @brief Constructs a SkipListNode.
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
  * @brief Constructs a Skip List.
  * Initializes the skip list with a head node.
  */
 SkipList::SkipList() {
     level = 0;
     head = new SkipListNode("", "", MAX_LEVEL);
 }
 
 /**
  * @brief Generates a random level for a new node.
  * @return A randomly generated level.
  */
 int SkipList::randomLevel() {
     int lvl = 0;
     while (rand() % 2 && lvl < MAX_LEVEL)
         lvl++;
     return lvl;
 }
 
 /**
  * @brief Inserts a key-value pair into the skip list.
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
  * @param key The key to search for.
  * @return The associated value if found, otherwise "NULL".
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
  * @brief Deletes a key from the skip list.
  * @param key The key to be deleted.
  * @return True if deletion is successful, otherwise false.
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
  * @return A vector containing all key-value pairs.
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
 