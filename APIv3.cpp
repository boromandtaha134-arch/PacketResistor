// API.cpp
#include "APIv3.h"

API* API::instance = nullptr;

API& API::getInstance() 
{
    if (!instance) 
    {
        instance = new API();
    }
    return *instance;
}

void API::pushDisplay(const std::string& request) 
{
    {
        std::lock_guard<std::mutex> lock(requestMutex);
        displayRequests.push(request);
    }
    requestCV.notify_one();
}

std::optional<std::string> API::popDisplay() 
{
    std::unique_lock<std::mutex> lock(requestMutex);
  
    requestCV.wait(lock, [this] { return !displayRequests.empty(); });
    if (displayRequests.empty()) return std::nullopt;
    auto request = displayRequests.front();
    displayRequests.pop();
    return request;
}

void API::pushInput(char input) {
    {
        std::lock_guard<std::mutex> lock(inputMutex);
        inputRequests.push(input);
    }
    inputCV.notify_one();
}

std::optional<char> API::popInput() {
    std::unique_lock<std::mutex> lock(inputMutex);
    inputCV.wait(lock, [this] { return !inputRequests.empty(); });
    if (inputRequests.empty()) return std::nullopt;
    auto input = inputRequests.front();
    inputRequests.pop();
    return input;
}

void API::pushPacket(const std::vector<u_char>& packet) {
    {
        std::lock_guard<std::mutex> lock(packetMutex);
        packets.push(packet);
    }

    packetCV.notify_one();
}

std::optional<std::vector<u_char>> API::popPacket() {
    std::unique_lock<std::mutex> lock(packetMutex);
    packetCV.wait(lock, [this] { return !packets.empty(); });
    if (packets.empty()) return std::nullopt;
    auto pkt = packets.front();
    packets.pop();
    return pkt;
}