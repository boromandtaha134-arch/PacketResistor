#include "input.h"
#include <atomic>
#include <thread>
#include <iostream>

std::atomic<bool> inputRunning{ false };

void dataGetter(const std::string_view& message, char* result)
{
    std::cout << "[input] " << message;

    char key;
    while (inputRunning) {
        if (std::cin >> key) {
            *result = key;
            if (key == 'q' || key == 'Q') {
                inputRunning = false;
            }
        }
    }
}

void Input::inputStart(const std::string_view& message, char* result)
{
    inputRunning = true;
    input = std::thread(dataGetter, message, result);
}

void Input::inputStop()
{
    inputRunning = false;
    if (input.joinable()) {
        input.join();
        std::cout << "[input] input thread clear\n";
    }
}
