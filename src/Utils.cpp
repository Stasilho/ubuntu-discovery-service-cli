#include "Utils.h"

#include <algorithm>
#include <arpa/inet.h>

namespace discoveryservice::cli::string
{

void ltrim(std::string& str)
{
    str.erase(
        str.begin(), 
        std::find_if(str.begin(), str.end(), [] (unsigned char c) { return !std::isspace(c); })
    );
}

void rtrim(std::string& str)
{
    str.erase(
        std::find_if(str.rbegin(), str.rend(), [] (unsigned char c) { return !std::isspace(c); }).base(), 
        str.end()
    );
}

void trim(std::string& str)
{
    ltrim(str);
    rtrim(str);
}

std::string trimmed(const std::string& str)
{
    std::string resultStr {str};
    trim(resultStr);
    
    return resultStr;
}

std::string convertUint32IpToString(uint32_t ip)
{
    in_addr ipAddr;
    ipAddr.s_addr = htonl(ip);
    return std::string{inet_ntoa(ipAddr)};
}

} // namespace discoveryservice::cli::string