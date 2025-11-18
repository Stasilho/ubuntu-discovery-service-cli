#pragma once

namespace discoveryservice::cli
{

class Config
{
public:
    virtual ~Config() = default;

    int getServicePort() const;
    void setServicePort(int port);

private:
    int m_servicePort {8090};
};

} // namespace discoveryservice::cli