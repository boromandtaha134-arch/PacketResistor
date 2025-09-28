#include "APIv3.h"
#include "input.h"
#include "capture.h"
#include "parser.h"

int main() 
{
    bool running = true;

    try
    {
        Input input;
        Capture capture;
        auto request = API::getInstance().popDisplay();

        if (request.has_value())
        {
            auto data = request.value();
            std::cout << data;
            // API tip : the API needs a struct to store the client and data both because core should know where does the request sendto know how to behave with that
        }

        
        while (running)
        {
            auto pktOpt = API::getInstance().popPacket();
            if (pktOpt) 
            {
                auto& pkt = pktOpt.value();
                std::cout << "Packet received\n";
            }
            else
            {
                std::cout << "Empty packet!\n";
            }
            if (!inputRunning) running = false;
        }
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Error: " << e.what() << ' ' << __FILE__ << '\n';
    }

    

    return 0;
}

