#pragma once

#include <WinSock2.h>
#include <functional>
#include <vector>
#include <mutex>
#include <string>
#include <memory>
#include <any>

namespace API
{
    struct ObserverResult 
    {
        int observerName;
        std::any value;
    };

    class ResultManager 
    {
    private:
        std::vector<ObserverResult> results;
        std::mutex mutex;
    public:
        void addResult(int observerName, char value)
        {
            std::lock_guard<std::mutex> lock(mutex);
            results.push_back({ observerName, value });
        }

        void addResult(int observerName, std::any value) 
        {
            std::lock_guard<std::mutex> lock(mutex);
            results.push_back({ observerName, value });
        }

        std::vector<ObserverResult> getResults() 
        {
            std::lock_guard<std::mutex> lock(mutex);
            return results;
        }

        void clearResults() 
        {
            std::lock_guard<std::mutex> lock(mutex);
            results.clear();
        }
    };

    struct DevsInfo
    {
        const char* name;
        const char* description;
    };

    class Observer {
    protected:
        ResultManager& resultManager;
    public:
        Observer(ResultManager& rm) : resultManager(rm) {}
        virtual ~Observer() = default;
        virtual void onPacketReceived(const u_char* packet) = 0;
        virtual void deviceBuffer(const char* name, const char* description) = 0;
        virtual void inputValue(const char input) = 0;
    };

    class API {
    private:
        static API* instance;
        std::vector<std::shared_ptr<Observer>> observers;
        std::mutex mutex;

        API() = default;

    public:
        static API& getInstance();

        void registerObserver(std::shared_ptr<Observer> observer);

        void notifyPacketReceived(const u_char* packet);
        void notifyBufferSet(const char* name, const char* description);
        void notifyInput(const char key);
    };
}
