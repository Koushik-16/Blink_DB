#include "parser.h"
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
std::vector<std::string> parseRESP(const std::string &request) {
    std::vector<std::string> tokens; 
    size_t pos = 0, length = request.size();

    while (pos < length) {
        if (request[pos] == '*') {
            pos++;
            int count = 0;
            while (pos < length && request[pos] != '\r') {
                count = count * 10 + (request[pos] - '0');
                pos++;
            }
            pos += 2;

            for (int i = 0; i < count && pos < length; i++) {
                if (request[pos] == '$') {
                    pos++;
                    int str_len = 0;
                    while (pos < length && request[pos] != '\r') {
                        str_len = str_len * 10 + (request[pos] - '0');
                        pos++;
                    }
                    pos += 2;

                    if (str_len > 0 && pos + str_len <= length) {
                        tokens.push_back(request.substr(pos, str_len));
                        pos += str_len + 2;
                    } else {
                        return {};
                    }
                }
            }
        } else if (request[pos] == '$') {
            pos++;
            int str_len = 0;
            while (pos < length && request[pos] != '\r') {
                str_len = str_len * 10 + (request[pos] - '0');
                pos++;
            }
            pos += 2;

            if (str_len > 0 && pos + str_len <= length) {
                tokens.push_back(request.substr(pos, str_len));
                pos += str_len + 2;
            }
        } else {
            return {};
        }
    }

    return tokens;
}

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
std::string handleRequest(StorageEngine &db, const std::string &request) {
    std::vector<std::string> tokens = parseRESP(request);

    if (tokens.empty())
        return "-ERR Invalid Command\r\n";

    std::string command = tokens[0];

    if (command == "SET" && tokens.size() == 3) {
        /**
         * @brief Handles the `SET` command.
         * 
         * Stores a key-value pair in the database.
         * 
         * @param tokens[1] The key to set.
         * @param tokens[2] The value to associate with the key.
         * @return "+OK\r\n" on success.
         */
        db.set(tokens[1], tokens[2]);
        return "+OK\r\n";
    } else if (command == "GET" && tokens.size() == 2) {
        /**
         * @brief Handles the `GET` command.
         * 
         * Retrieves the value associated with a key from the database.
         * 
         * @param tokens[1] The key to retrieve.
         * @return The value in RESP format, or "$-1\r\n" if the key does not exist.
         */
        std::string value = db.get(tokens[1]);
        return value == "NULL" ? "$-1\r\n" : "$" + std::to_string(value.size()) + "\r\n" + value + "\r\n";
    } else if (command == "DEL" && tokens.size() == 2) {
        /**
         * @brief Handles the `DEL` command.
         * 
         * Deletes a key-value pair from the database.
         * 
         * @param tokens[1] The key to delete.
         * @return ":1\r\n" if the key was deleted, or ":0\r\n" if the key did not exist.
         */
        return db.del(tokens[1]) ? ":1\r\n" : ":0\r\n";
    } else if (command == "CONFIG") {
        /**
         * @brief Handles the `CONFIG` command.
         * 
         * Returns a static configuration response.
         * 
         * @return A RESP-formatted configuration response.
         */
        return "*2\r\n$4\r\ndbnum\r\n$1\r\n1\r\n";
    } else {
        /**
         * @brief Handles unknown commands.
         * 
         * Returns an error response for unrecognized commands.
         * 
         * @return "-ERR Unknown Command\r\n".
         */
        return "-ERR Unknown Command\r\n";
    }
}