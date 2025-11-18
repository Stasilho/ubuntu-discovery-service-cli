#include "TcpClient.h"

#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

#include "Config.h"

using discoveryservice::cli::Config;

namespace discoveryservice::cli::io
{

int TcpClient::sendRequest(
    const discoveryservice::cli::Config& config,
    int requestCode,
    std::vector<char>& bufferOut)
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(config.getServicePort());
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    if (connect(clientSocket, (sockaddr*) &serverAddress, sizeof(serverAddress)) < 0) {
        perror("connect");
        return -1;
    }

    char bytes[4];
    memcpy(bytes, &requestCode, sizeof(int));
    send(clientSocket, bytes, 4, 0);

    char buffer[1024];
    ssize_t bytesReceived;
    int returnCode {};

    while (true) {
        bytesReceived = read(clientSocket, buffer, sizeof(buffer));

        if (bytesReceived == -1) {
            perror("read");
            returnCode = -1;
            break;
        }
        else if (bytesReceived == 0) {
            break;
        }

        bufferOut.insert(bufferOut.end(), buffer, buffer + bytesReceived);

        if (bytesReceived < sizeof(buffer)) {
            break;
        }
    }

    close(clientSocket);

    return returnCode;
}

}; // namespace discoveryservice::cli::io