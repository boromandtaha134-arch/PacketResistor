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

void API::pushDisplay(const DisplayRequest& request) 
{
    {
        std::lock_guard<std::mutex> lock(requestMutex);
        displayRequests.push(request);
    }
    requestCV.notify_all();
}

std::optional<std::string> API::popDisplay(int client) 
{
    std::unique_lock<std::mutex> lock(requestMutex);
 
    requestCV.wait(lock, [this, client] 
    {
        for (auto req = displayRequests; !req.empty(); req.pop()) 
        {
            if (req.front().client == client) return true;
        }
        return false;
    });
    while (!displayRequests.empty()) 
    {
        auto request = displayRequests.front();
        if (request.client == client) 
        {
            displayRequests.pop();
            return request.message;
        }
        displayRequests.pop();
        displayRequests.push(request);
    }
    return std::nullopt;
}

void API::pushInput(int client, char input) 
{
    {
        std::lock_guard<std::mutex> lock(inputMutex);
        inputRequests.push(std::make_pair(client, input));
    }
    inputCV.notify_all();
}

std::optional<char> API::popInput(int client) 
{
    std::unique_lock<std::mutex> lock(inputMutex);
    inputCV.wait(lock, [this, client] 
    {
        for (auto inp = inputRequests; !inp.empty(); inp.pop()) 
        {
            if (inp.front().first == client) return true;
        }
        return false;
    });

    while (!inputRequests.empty()) 
    {
        auto input = inputRequests.front();
        if (input.first == client) 
        {
            inputRequests.pop();
            return input.second;
        }
        inputRequests.pop();
        inputRequests.push(input);
    }
    return std::nullopt;
}

void API::pushPacket(const Packet& packet) 
{
    {
        std::lock_guard<std::mutex> lock(packetMutex);
        packets.push(packet);
    }

    packetCV.notify_all();
}

std::optional<std::vector<u_char>> API::popPacket(int client) 
{
    std::unique_lock<std::mutex> lock(packetMutex);
    packetCV.wait(lock, [this, client] 
    {
        for (auto pkt = packets; !pkt.empty(); pkt.pop()) 
        {
            if (pkt.front().client == client) return true;
        }
        return false;
        });
    while (!packets.empty()) 
    {
        auto packet = packets.front();
        if (packet.client == client) 
        {
            packets.pop();
            return packet.packetData;
        }
        packets.pop();
        packets.push(packet);
    }
    return std::nullopt;
}

void API::pushParsedPacket(ParsedPacket& packet)
{
    {
        std::lock_guard<std::mutex> lock(parseMutex);
        parsedPackets.push(packet);
    }

    parseCV.notify_all();
}

std::optional<ParsedPacket> API::popParsedPacket(int client)
{
    std::unique_lock<std::mutex> lock(parseMutex);
    parseCV.wait(lock, [this, client] 
    {
        for (auto pkt = parsedPackets; !pkt.empty(); pkt.pop()) 
        {
            if (pkt.front().client == client) return true;
        }
        return false;
    });
    while (!parsedPackets.empty())
    {
        auto packet = parsedPackets.front();
        if (packet.client == client)
        {
            parsedPackets.pop();
            return packet;
        }
        parsedPackets.pop();
        parsedPackets.push(packet);
    }
    return std::nullopt;
}


