/**
 * @file main.cpp
 * @brief Entry point for the key-value store application.
 *
 * This file defines the main function and the REPL (Read-Eval-Print Loop) 
 * for interacting with the storage engine.
 */

 #include <iostream>
 #include <unordered_map>
 #include <list>
 #include <fstream>
 #include <sstream>
 #include <string>
 #include <vector>
 #include "storage_engine.h"
 
 /**
  * @brief Starts the interactive REPL loop for user interaction.
  *
  * This function continuously prompts the user for commands, processes them,
  * and interacts with the StorageEngine accordingly.
  *
  * @param db Reference to the StorageEngine instance.
  */
 void startREPL(StorageEngine& db) {
     std::string command;
     while (true) {
         std::cout << "User> ";
         std::getline(std::cin, command);
 
         if (command.empty()) continue;
 
         std::istringstream iss(command);
         std::string operation, key, value;
         iss >> operation;
 
         if (operation == "EXIT") {
             std::cout << "Exiting...\n";
             break;
         }
         
         if (operation == "SET") {
             if (!(iss >> key >> value)) {
                 std::cout << "Usage: SET <key> <value>\n";
                 continue;
             }
             db.set(key, value);
             std::cout << "OK\n";
         } else if (operation == "GET") {
             if (!(iss >> key)) {
                 std::cout << "Usage: GET <key>\n";
                 continue;
             }
             std::string result = db.get(key);
             std::cout << (result == "NULL" ? "Key not found" : result) << std::endl;
         } else if (operation == "DEL") {
             if (!(iss >> key)) {
                 std::cout << "Usage: DEL <key>\n";
                 continue;
             }
             std::cout << (db.del(key) ? "Deleted" : "Key not found") << std::endl;
         } else if (operation == "SAVE") {
             db.save_to_file();
             std::cout << "Database saved.\n";
         } else {
             std::cout << "Invalid command. Available commands: SET, GET, DEL, SAVE, EXIT\n";
         }
     }
 }
 
 /**
  * @brief Main function that initializes the database and starts the REPL.
  *
  * @return int Returns 0 on successful execution.
  */
 int main() {
     StorageEngine db;
     startREPL(db);
     return 0;
 }