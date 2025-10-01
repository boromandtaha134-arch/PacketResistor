#pragma once

#include "APIv3.h"
#include <thread>
#include <atomic>
#include <string_view>
#include <iostream>

std::atomic<bool> inputRunning{ true };

void inputThreadFunc() 
{
    while (inputRunning) 
    {
        char key;
        if (std::cin >> key) 
        {
            if (key == 'q' || key == 'Q')
            {
                API::getInstance().pushInput(CORE, key);
            }
            else
            {
                API::getInstance().pushInput(CAPTURE, key);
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
        inputRunning = false;
        if (inputThread.joinable()) inputThread.join();
    }
};
