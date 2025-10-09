#include "APIv4.h"
#include <iostream>
#include <thread>

API* API::instance = nullptr;

API& API::getInstance() {
    if (!instance) {
        instance = new API();
    }
    return *instance;
}

void API::pushMessage(Message msg) {
    messageQueue.enqueue(msg);
    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "[API] Pushed message type " << static_cast<int>(msg.type) << " for client " << static_cast<int>(msg.client) << "\n";
    }
}

std::optional<MessageData> API::popMessage(int client, MessageType type) 
{
    Message msg;
    while (running.load()) 
    {
        if (messageQueue.try_dequeue(msg)) 
        {
            if (msg.client == client && msg.type == type) 
            {
                {
                    std::lock_guard<std::mutex> lock(cout_mutex);
                    std::cout << "[API] Popped message type " << static_cast<int>(type) << " for client " << static_cast<int>(client) << "\n";
                }
                return msg.data;
            }
            else 
            {
                messageQueue.enqueue(msg);
            }
        }
        std::this_thread::yield();
    }
    return std::nullopt;
}

void API::stop() 
{
    running.store(false);
}

API::~API() 
{
    stop();
}