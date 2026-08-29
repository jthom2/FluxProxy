#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>


#define MY_SOCK_PATH "/tmp/my_runtime_socket.sock"

#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)

int main()
{
    std::cout << "FluxProxy starting..." << "\n";

    struct sockaddr_un my_addr;     // Unix specific sockaddr_in


    memset(&my_addr, 0, sizeof(struct sockaddr_un));
    my_addr.sun_family = AF_UNIX;

    strncpy(my_addr.sun_path, MY_SOCK_PATH,
            sizeof(my_addr.sun_path) - 1);

    unlink(my_addr.sun_path);       // Clean path from previous bind()'s

// Create Socket
    int serverSocket = socket(AF_UNIX, SOCK_STREAM, 0); // (domain, type, protocol) => (IPv4, TCP, default/auto)

    if (serverSocket == -1)
    {
        std::cerr << "Failed to create socket.\n";
        return 1;

    }

    std::cout << "Socket created. File descriptor: "
              << serverSocket << "\n";



// Bind Socket
    int serverBind = bind(serverSocket, (struct sockaddr *) &my_addr, sizeof (struct sockaddr_un));

    if (serverBind < 0)
    {
        std::cerr << "Bind failed\n";
        handle_error("bind");
        return 1;
    } else
    {
        std::cout << "Bind success: " << serverBind << "\n";
    }

    close(serverSocket);

    return 0;
}


