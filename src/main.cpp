#include <memory>

#include "Config.h"
#include "Session.h"

using discoveryservice::cli::Config;
using discoveryservice::cli::Session;

int main() {
    Config config; // may fill in values from cli args
    std::unique_ptr<Session> session {new Session{config}};
    return session->run();
}