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
        Parser parser;
        auto request = API::getInstance().popDisplay(CAPTURE);

        if (request.has_value())
        { 
            auto data = request.value();
            std::cout << data;
        }
        
        bool running = true;
        while (running) 
        {
            auto pktOpt = API::getInstance().popPacket(CORE);
            if (pktOpt.has_value()) 
            {
                auto& pkt = pktOpt.value();
                std::cout << "[Core] Packet received, size: " << pkt.size() << "\n";

            }

            auto parsedPkt = API::getInstance().popParsedPacket(CORE);
            if (parsedPkt.has_value())
            {
                auto pktParsedData = parsedPkt.value();
                for (int i = 0; i < pktParsedData.payload.size(); ++i)
                {
                    /*here all the analized an be shown*/
                    std::cout << "payload is: " << pktParsedData.payload[i] << '\n';
                }
            }

            auto inpOpt = API::getInstance().popInput(CORE);
            if (inpOpt.has_value() && (inpOpt.value() == 'q' || inpOpt.value() == 'Q')) 
            {
                running = false;
            }
        }
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Error: " << e.what() << ' ' << __FILE__ << '\n';
    }

    

    return 0;
}

