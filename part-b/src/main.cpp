#include "server.h"

/**
 * @file main.cpp
 * @brief Entry point for the server application.
 * 
 * This file contains the `main` function, which initializes the storage engine
 * and starts the TCP server to handle client requests.
 */

/**
 * @brief Main function of the server application.
 * 
 * The `main` function initializes the `StorageEngine` instance and starts the
 * TCP server by calling the `startTCPServer` function.
 * 
 * @return Returns 0 on successful execution.
 */
int main() {
    StorageEngine db; ///< Instance of the storage engine to manage key-value data.
    startTCPServer(db); ///< Starts the TCP server to handle client requests.
    return 0;
}