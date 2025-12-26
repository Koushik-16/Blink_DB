#include "server.h"
#include "parser.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/epoll.h>

#define SERVER_PORT 9001
#define MAX_EVENTS 100

/**
 * @brief Starts a TCP server that listens for incoming connections and processes client requests.
 * 
 * This function initializes a TCP server socket, binds it to a port, and listens for incoming
 * connections. It uses the epoll mechanism to handle multiple client connections efficiently.
 * Each client request is processed using the `handleRequest` function, and the response is sent back.
 * 
 * @param db Reference to the StorageEngine object used to handle client requests.
 */
void startTCPServer(StorageEngine &db)
{
    /**
     * @brief Create a socket for the server.
     * 
     * The socket is created using the `socket` system call with the `AF_INET` address family
     * and `SOCK_STREAM` type for TCP communication.
     */
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        std::cerr << "Error: Socket creation failed\n";
        return;
    }

    /**
     * @brief Configure the server address structure.
     * 
     * The server address is set to listen on all available interfaces (`INADDR_ANY`) and
     * the port defined by `SERVER_PORT`.
     */
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    /**
     * @brief Bind the socket to the specified port.
     * 
     * The `bind` system call associates the socket with the server address and port.
     * If binding fails, the server exits with an error message.
     */
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        std::cerr << "Error: Bind failed\n";
        close(server_fd);
        return;
    }

    /**
     * @brief Start listening for incoming connections.
     * 
     * The `listen` system call puts the server socket into a passive mode where it waits
     * for incoming connection requests.
     */
    if (listen(server_fd, 10) == -1)
    {
        std::cerr << "Error: Listen failed\n";
        close(server_fd);
        return;
    }

    /**
     * @brief Create an epoll instance for managing multiple connections.
     * 
     * The `epoll_create1` system call creates an epoll instance, which is used to monitor
     * multiple file descriptors for events.
     */
    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1)
    {
        std::cerr << "Error: epoll_create failed\n";
        close(server_fd);
        return;
    }

    /**
     * @brief Add the server socket to the epoll instance.
     * 
     * The server socket is added to the epoll instance to monitor it for incoming connections.
     */
    epoll_event event{};
    event.data.fd = server_fd;
    event.events = EPOLLIN;
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event);

    epoll_event events[MAX_EVENTS];

    std::cout << "Server started on port " << SERVER_PORT << "\n";

    /**
     * @brief Main server loop to handle incoming connections and client requests.
     * 
     * The server uses `epoll_wait` to wait for events on the monitored file descriptors.
     * It handles new client connections and processes client requests in this loop.
     */
    while (true)
    {
        int num_events = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);

        for (int i = 0; i < num_events; i++)
        {
            if (events[i].data.fd == server_fd)
            {
                /**
                 * @brief Accept a new client connection.
                 * 
                 * The `accept` system call is used to accept a new connection from a client.
                 * The new client socket is added to the epoll instance for monitoring.
                 */
                int client_fd = accept(server_fd, nullptr, nullptr);
                epoll_event client_event{};
                client_event.data.fd = client_fd;
                client_event.events = EPOLLIN;
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_event);
            }
            else
            {
                /**
                 * @brief Handle a client request.
                 * 
                 * The server reads data from the client socket, processes the request using
                 * the `handleRequest` function, and sends the response back to the client.
                 */
                char buffer[1024] = {0};
                int client_fd = events[i].data.fd;
                ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer));

                if (bytes_read <= 0)
                {
                    /**
                     * @brief Close the client connection if no data is received.
                     * 
                     * If the client disconnects or an error occurs, the client socket is removed
                     * from the epoll instance and closed.
                     */
                    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, nullptr);
                    close(client_fd);
                }
                else
                {
                    /**
                     * @brief Process the client request and send a response.
                     * 
                     * The `handleRequest` function processes the request and generates a response,
                     * which is then sent back to the client.
                     */
                    std::string response = handleRequest(db, std::string(buffer, bytes_read));
                    send(client_fd, response.c_str(), response.size(), 0);
                }
            }
        }
    }
}