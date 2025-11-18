#include "ConnectionPrinter.h"

#include <iostream>
#include <sstream>
#include <iomanip>

#include "ConnectionDeserializer.h"
#include "Utils.h"

namespace discoveryservice::cli
{

void ConnectionPrinter::print(const ConnectionDeserializer& deserializer) const
{
    const auto& connectionsPerInterface {deserializer.getEthConnectionsPerInterfaceNames()};
    std::vector<std::string> activeInterfaces;
    for (const auto& [ifName, numc] : connectionsPerInterface) {
        if (numc > 0) {
            activeInterfaces.push_back(ifName);
        }
    }

    if (activeInterfaces.empty()) {
        std::cout << "no active connections found" << std::endl;
        return;
    }

    std::cout << "device has ethernet connections on " << activeInterfaces.size() << " interface(s):" << std::endl;
    for (const auto& ifName : activeInterfaces) {
        std::cout << ifName << std::endl;
    }
    std::cout << std::endl << "connections:" << std::endl;

    const auto& connections {deserializer.getConnections()};
    for (const auto& connection : connections) {
        std::string ipStr {
            connection.ipAddress == 0 ?
                "none" :
                string::convertUint32IpToString(connection.ipAddress)
        };

        std::cout 
        << "if: " << connection.ifName 
        << ", mac: " << formatMacAddress(connection.mac) 
        << ", IP: " << ipStr
        << std::endl;
    }
}

std::string ConnectionPrinter::formatMacAddress(
    const std::array<unsigned char, 6> &mac) const
{
    std::ostringstream oss;
    for (size_t i {}; i < mac.size(); ++i) {
        if (i != 0) {
            oss << ":";
        }
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(mac[i]);
    }

    return oss.str();
}

} // namespace discoveryservice::cli