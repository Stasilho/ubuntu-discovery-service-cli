#pragma once

#include <string>
#include <cstdint>

namespace discoveryservice::cli::string
{

void ltrim(std::string& str);

void rtrim(std::string& str);

void trim(std::string& str);

std::string trimmed(const std::string& str);

std::string convertUint32IpToString(uint32_t ip);

} // namespace discoveryservice::cli::string