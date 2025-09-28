#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <string>
#include <optional>
#include <WinSock2.h>

class API {
private:
    static API* instance;
    std::mutex requestMutex, inputMutex, packetMutex;
    std::condition_variable requestCV, inputCV, packetCV;
    std::queue<std::string> displayRequests;
    std::queue<char> inputRequests;
    std::queue<std::vector<u_char>> packets;

    API() = default;

public:
    static API& getInstance();

    void pushDisplay(const std::string& req);
    std::optional<std::string> popDisplay();

    void pushInput(char input);
    std::optional<char> popInput();

    void pushPacket(const std::vector<u_char>& packet);
    std::optional<std::vector<u_char>> popPacket();

    ~API() = default;
};