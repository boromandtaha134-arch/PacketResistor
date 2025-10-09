#pragma once

#include <vector>
#include <string>
#include <optional>
#include <atomic>
#include <variant>
#include "concurrentqueue.h"
#include "packetHeaders.h"

#define CORE 0x01
#define CAPTURE 0x04
#define PARSER 0x08

using MessageData = std::variant<
    std::string,            // MSG_DISPLAY (prompt)
    char,                   // MSG_INPUT
    std::vector<u_char>,    // MSG_PACKET
    ParsedPacket            // MSG_PARSED_PACKET
>;

enum MessageType 
{
    MSG_DISPLAY,      
    MSG_INPUT,        
    MSG_PACKET,       
    MSG_PARSED_PACKET 
};

struct Message 
{
    MessageType type;
    int client;
    MessageData data; 
};

class API 
{
private:
    static API* instance;
    moodycamel::ConcurrentQueue<Message> messageQueue;
    std::atomic<bool> running{ true };
    std::mutex cout_mutex;

    API() = default;

public:
    static API& getInstance();
    void pushMessage(Message msg);
    std::optional<MessageData> popMessage(int client, MessageType type);
    void stop();
    ~API();
};