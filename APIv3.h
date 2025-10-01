#pragma once

#include "packetHeaders.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>


#define CORE 0x00
#define CAPTURE 0x01
#define PARSER 0x02

struct DisplayRequest
{
    std::string message;
    int client;
};

struct Packet
{
    std::vector<u_char> packetData;
    int client;
};

class API {
private:
    static API* instance;
    std::mutex requestMutex, inputMutex, packetMutex, parseMutex;
    std::condition_variable requestCV, inputCV, packetCV, parseCV;
    std::queue<DisplayRequest> displayRequests;
    std::queue<std::pair<char, int>> inputRequests;
    std::queue<Packet> packets;
    std::queue<ParsedPacket> parsedPackets;

    API() = default;

public:
    static API& getInstance();

    void pushDisplay(const DisplayRequest& request);
    std::optional<std::string> popDisplay(int client);

    void pushInput(int destnation, char input);
    std::optional<char> popInput(int client);

    void pushPacket(const Packet& packet);
    std::optional<std::vector<u_char>> popPacket(int client);

    void pushParsedPacket(ParsedPacket& packet);
    std::optional<ParsedPacket> popParsedPacket(int client);

    ~API() = default;
};