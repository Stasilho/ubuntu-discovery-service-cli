#pragma once

#include <string>
#include <array>

namespace discoveryservice::cli
{

class ConnectionDeserializer;



class ConnectionPrinter
{
public:
    virtual ~ConnectionPrinter() = default;

    void print(const ConnectionDeserializer& deserializer) const;

private:
    std::string formatMacAddress(const std::array<unsigned char, 6>& mac) const;
};


} // namespace discoveryservice::cli