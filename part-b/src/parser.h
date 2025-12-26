#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include "storage_engine.h"

/**
 * @brief Parses a RESP (REdis Serialization Protocol) request into tokens.
 * 
 * This function takes a RESP-formatted request string and extracts the individual
 * tokens (commands and arguments). It supports parsing arrays and bulk strings
 * as defined by the RESP protocol.
 * 
 * @param request The RESP-formatted request string.
 * @return A vector of strings containing the parsed tokens. Returns an empty vector if parsing fails.
 */
std::vector<std::string> parseRESP(const std::string &request);

/**
 * @brief Handles a client request by executing the appropriate command.
 * 
 * This function processes a client request by parsing it into tokens, identifying
 * the command, and executing it using the provided `StorageEngine` instance. It
 * supports commands like `SET`, `GET`, `DEL`, and `CONFIG`.
 * 
 * @param db Reference to the `StorageEngine` object used to execute commands.
 * @param request The RESP-formatted client request string.
 * @return A RESP-formatted response string based on the command execution result.
 */
std::string handleRequest(StorageEngine &db, const std::string &request);

#endif