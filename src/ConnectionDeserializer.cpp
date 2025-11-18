#include "ConnectionDeserializer.h"

#include <iostream>
#include <cstring>

namespace discoveryservice::cli
{

const std::map<std::string, int>& ConnectionDeserializer::getEthConnectionsPerInterfaceNames() const
{
    return m_ethConnectionsPerInterfaceNames;
}

const std::vector<EthConnection>& ConnectionDeserializer::getConnections() const
{
    return m_connections;
}

/**
 * memory layout:
 * | int num interfaces | for each ifname: char[16] ifname |.
 * for each interface name: | int num connections per interface | 
 *                          |for each connection: char[6] device mac |
 */
void ConnectionDeserializer::deserialize(const std::vector<char>& bytes)
{
    const char* data {bytes.data()};
    size_t pos {};

    int numInterfaces {};
    std::memcpy(&numInterfaces, data + pos, sizeof(int));
    pos += sizeof(int);

    // read interface names
    for (size_t i {}; i < numInterfaces; ++i) {
        std::string ifName {data + pos, strlen(data + pos)};
        pos += 16;
        m_ethConnectionsPerInterfaceNames[ifName] = 0;
    }

    // read connections
    for (auto it {m_ethConnectionsPerInterfaceNames.begin()}; it != m_ethConnectionsPerInterfaceNames.end(); it++) {
        int numConnections {};
        std::memcpy(&numConnections, data + pos, sizeof(int));
        pos += sizeof(int);
        it->second = numConnections;

        for (size_t i {}; i < numConnections; ++i) {
            EthConnection ethConnection {.ifName = it->first};
            char macChar[6];
            std::memcpy(macChar, data + pos, 6);
            pos += 6;
            unsigned char* mac {reinterpret_cast<unsigned char*>(macChar)};
            std::memcpy(ethConnection.mac.data(), mac, 6);

            //char intBytes[4];
            std::memcpy(&ethConnection.ipAddress, data + pos, 4);
            pos += 4;

            m_connections.push_back(std::move(ethConnection));
        }
    }
}

} // namespace discoveryservice::cli