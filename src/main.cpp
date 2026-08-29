#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>


#define MY_SOCK_PATH "/tmp/my_runtime_socket.sock"

#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)



int main()
{
    std::cout << "\n          Server starting...\n\n";

    struct sockaddr_un my_addr;     // Unix specific sockaddr_in


    memset(&my_addr, 0, sizeof(struct sockaddr_un));
    my_addr.sun_family = AF_UNIX;

    strncpy(my_addr.sun_path, MY_SOCK_PATH,sizeof(my_addr.sun_path) - 1);

    unlink(my_addr.sun_path);       // Clean path from previous bind()'s



// Create Socket ////////////////////////////////////////////////
    int serverSocket = socket(AF_UNIX, SOCK_STREAM, 0); // (domain, type, protocol) => (filesystem, TCP, default/auto)

    if (serverSocket == -1)
    {
        std::cerr << "          Failed to create socket.\n";
        return 1;

    }

    std::cout << "          Socket created. File descriptor: "
              << serverSocket << "\n";



// Bind Socket ////////////////////////////////////////////////
    int serverBind = bind(serverSocket, (struct sockaddr *) &my_addr, sizeof (struct sockaddr_un));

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

    unlink(MY_SOCK_PATH);

    return 0;
}


