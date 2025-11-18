#include "Config.h"

namespace discoveryservice::cli
{

//

int Config::getServicePort() const
{
    return m_servicePort;
}

void Config::setServicePort(int port)
{
    m_servicePort = port;
}

} // namespace discoveryservice::cli