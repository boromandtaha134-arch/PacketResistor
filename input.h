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
            API::getInstance().pushInput(key);
            if (key == 'q' || key == 'Q') 
            {
                inputRunning = false;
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
