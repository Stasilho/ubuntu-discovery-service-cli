#pragma once

#include <string>
#include <map>
#include <vector>
#include <array>
#include <cstdint>

namespace discoveryservice::cli
{

struct EthConnection
{
    std::string ifName {};
    std::array<unsigned char, 6> mac {};
    uint32_t ipAddress {};
};

class ConnectionDeserializer
{
public:
    virtual ~ConnectionDeserializer() = default;

    const std::map<std::string, int>& getEthConnectionsPerInterfaceNames() const;
    const std::vector<EthConnection>& getConnections() const;

    void deserialize(const std::vector<char>& bytes);

private:
    std::map<std::string, int> m_ethConnectionsPerInterfaceNames;
    std::vector<EthConnection> m_connections;
};

} // namespace discoveryservice::cli