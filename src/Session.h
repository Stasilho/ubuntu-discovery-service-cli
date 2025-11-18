#pragma once

#include <string>

#include "Config.h"

namespace discoveryservice::cli
{

class Session
{
public:
    Session(const discoveryservice::cli::Config& config);
    virtual ~Session() = default;

    int run();

private:
    discoveryservice::cli::Config m_config;

    // private methods
    void processInput(const std::string& input);

    void processShowConnections();
};

}; // namespace discoveryservice::cli