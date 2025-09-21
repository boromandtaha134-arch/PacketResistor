#include "API.h"

API::API* API::API::instance = nullptr;

API::API& API::API::getInstance() {
    if (!instance) {
        instance = new API();
    }
    return *instance;
}

void API::API::registerObserver(std::shared_ptr<Observer> observer) {
    std::lock_guard<std::mutex> lock(mutex);
    observers.push_back(observer);
}

void API::API::notifyPacketReceived(const u_char* packet) {
    std::lock_guard<std::mutex> lock(mutex);
    for (const auto& observer : observers) 
    {
        observer->onPacketReceived(packet);
    }
}

void API::API::notifyBufferSet(const char* name, const char* description)
{
    std::lock_guard<std::mutex> lock(mutex);
    for (const auto& observer : observers)
    {
        observer->deviceBuffer(name, description);
    }
}

void API::API::notifyInput(const char key)
{
    std::lock_guard<std::mutex> lock(mutex);
    for (const auto& observer : observers)
    {
        observer->inputValue(key);
    }
}