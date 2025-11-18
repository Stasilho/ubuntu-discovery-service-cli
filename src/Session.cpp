#include "Session.h"

#include <iostream>

#include "Config.h"
#include "TcpClient.h"
#include "ConnectionDeserializer.h"
#include "ConnectionPrinter.h"
#include "Utils.h"

using discoveryservice::cli::io::TcpClient;

namespace discoveryservice::cli
{

Session::Session(const Config& config)
    : m_config{config}
{
}

int Session::run()
{
    while (true) {
        std::cout << ">>";
        std::string input;
        std::getline(std::cin, input);

        processInput(string::trimmed(input));
    }

    return 0;
}

void Session::processInput(const std::string& input)
{
    if (input == "show") {
        processShowConnections();
    }
    else if (input == "exit") {
        exit(0);
    }
    else {
        std::cout << "unknown input...";
    }
}

void Session::processShowConnections()
{
    TcpClient tcpClient;
    std::vector<char> responseData;

    if (tcpClient.sendRequest(m_config, 1, responseData) == 0) {
        ConnectionDeserializer deserializer;
        deserializer.deserialize(responseData);

        ConnectionPrinter connectionPrinter;
        connectionPrinter.print(deserializer);
    }
}

}; // namespace discoveryservice::cli