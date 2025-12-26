#ifndef SERVER_H
#define SERVER_H

#include "storage_engine.h"

/**
 * @file server.h
 * @brief Declares the function to start the TCP server.
 * 
 * This header file contains the declaration of the `startTCPServer` function,
 * which initializes and runs the TCP server to handle client requests.
 */

/**
 * @brief Starts a TCP server to handle client requests.
 * 
 * This function initializes a TCP server, listens for incoming connections,
 * and processes client requests using the provided `StorageEngine` instance.
 * 
 * @param db Reference to the `StorageEngine` object used to handle client requests.
 */
void startTCPServer(StorageEngine &db);

#endif