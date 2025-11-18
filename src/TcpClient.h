#pragma once

#include <vector>

#include "Config.h"

namespace discoveryservice::cli::io
{

class TcpClient
{
public:
    virtual ~TcpClient() = default;

    int sendRequest(
        const discoveryservice::cli::Config& config,
        int requestCode,
        std::vector<char>& bufferOut);

private:
    //
};

}; // namespace discoveryservice::cli::io