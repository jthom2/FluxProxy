#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
int main()
{
    std::cout << "FluxProxy starting..." << std::endl;

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0); // (domain, type, protocol) -> (IPv4, TCP, default/auto)

    if (serverSocket == -1)
    {
        std::cerr << "Failed to create socket.\n";
        return 1;
    }

    std::cout << "Socket created. File descriptor: "
              << serverSocket << "\n";

    close(serverSocket);

    return 0;
}


