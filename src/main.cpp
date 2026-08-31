#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>


#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)



int main()
{
    std::cout << "\n          Server starting...\n\n";

    struct sockaddr_in serverAddress{};
    
    
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);   // htons() handles byte order

    // converts human readable IPv4 to binary IPv4 representation
    inet_pton(
    AF_INET,
    "127.0.0.1",
    &serverAddress.sin_addr
);




// Create Socket ////////////////////////////////////////////////
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0); // (domain, type, protocol) => (filesystem, TCP, default/auto)

    if (serverSocket == -1)
    {
        std::cerr << "          Failed to create socket.\n";
        return 1;

    }

    std::cout << "          Socket created. File descriptor: "
              << serverSocket << "\n";



// Bind Socket ////////////////////////////////////////////////
    int serverBind = bind(serverSocket, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress));

    if (serverBind < 0)
    {
        std::cerr << "          Bind failed\n";
        handle_error("bind");
    } else
    {
        std::cout << "          Bind success: " << serverBind << "\n";
    }



// Listen Socket ////////////////////////////////////////////////
    int serverListen = listen(serverSocket, 10);

    if (serverListen < 0)
    {
        std::cerr << "          Listen failed\n";
        handle_error("listen");
    } else
    {
        std::cout << "          Listen success: " << serverListen << "\n";
    }



// Accept Socket ////////////////////////////////////////////////

    struct sockaddr_storage their_addr;
    socklen_t addr_size;

    addr_size = sizeof their_addr;

    std::cout << "          Awaiting client connection...\n";

    int serverAccept = accept(serverSocket, (struct sockaddr *)&their_addr, &addr_size);

    if (serverAccept < 0)
    {
        std::cerr << "          Failed to Accept.\n";
        handle_error("accept");
    } else
    {
        std::cout << "          Accept success." << serverAccept << "\n";
    }




// Close Socket
    close(serverAccept);
    close(serverSocket);



    return 0;
}


