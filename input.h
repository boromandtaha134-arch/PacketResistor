#pragma once

#include "APIv4.h"
#include <thread>
#include <atomic>
#include <iostream>

std::atomic<bool> running{ true };

void inputThreadFunc() 
{
    while (running) 
    {
        char key;
        if (std::cin >> key) 
        {
            if (key == 'q' || key == 'Q')
            {
                running.store(false);
            }
            else
            {
                API::getInstance().pushMessage({ MSG_INPUT, CAPTURE, key });
            }
        }
    }
}

class Input 
{
private:
    std::thread inputThread;
public:
    Input() 
    {
        inputThread = std::thread(inputThreadFunc);
    }
    ~Input() 
    {
        running = false;
        if (inputThread.joinable()) inputThread.join();
    }
};
