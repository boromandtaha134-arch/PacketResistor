#include "APIv4.h"
#include "input.h"
#include "capture.h"
#include "parser.h"
#include <iomanip>
#include <cctype>

void printPayload(const std::vector<u_char>& payload) 
{
    if (payload.empty()) 
    {
        std::cout << "  Payload: (empty)\n";
        return;
    }

    std::cout << "  Payload size: " << payload.size() << " bytes\n";
    std::cout << "  Payload (Hex | ASCII):\n";

    for (size_t i = 0; i < payload.size(); i += 16) 
    {
        std::cout << "    " << std::hex << std::setw(4) << std::setfill('0') << i << ": ";
        for (size_t j = i; j < i + 16 && j < payload.size(); ++j) 
        {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)payload[j] << " ";
        }
        for (size_t j = payload.size() - i; j < 16 && i + 16 > payload.size(); ++j) 
        {
            std::cout << "   ";
        }
        std::cout << "| ";
        for (size_t j = i; j < i + 16 && j < payload.size(); ++j) 
        {
            if (std::isprint(payload[j])) 
            {
                std::cout << payload[j];
            }
            else 
            {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::dec; 
}

int main() 
{
    Input input;
    Capture capture;
    Parser parser;

    while (running) 
    {
        auto displayOpt = API::getInstance().popMessage(CORE, MSG_DISPLAY);
        if (displayOpt) 
        {
            if (displayOpt && std::holds_alternative<std::string>(*displayOpt)) 
            {
                std::cout << std::get<std::string>(*displayOpt);
            }
        }

        auto packetOpt = API::getInstance().popMessage(CORE, MSG_PACKET);
        if (packetOpt) 
        {
            if (packetOpt && std::holds_alternative<std::vector<u_char>>(*packetOpt))
            {
                std::cout << "[Core]packet recieved\n";
            }
        }

        auto parsedOpt = API::getInstance().popMessage(CORE, MSG_PARSED_PACKET);
        if (parsedOpt) 
        {
            if (parsedOpt && std::holds_alternative<ParsedPacket>(*parsedOpt))
            {
                auto parsed = std::get<ParsedPacket>(*parsedOpt);
                if (parsed.error.empty())
                {
                    std::cout << "[Core] Parsed Packet Details:\n";
                    std::cout << "  Src IP: " << ((parsed.ip.src_ip >> 24) & 0xFF) << "."
                        << ((parsed.ip.src_ip >> 16) & 0xFF) << "."
                        << ((parsed.ip.src_ip >> 8) & 0xFF) << "."
                        << (parsed.ip.src_ip & 0xFF) << "\n";
                    std::cout << "  Dst IP: " << ((parsed.ip.dest_ip >> 24) & 0xFF) << "."
                        << ((parsed.ip.dest_ip >> 16) & 0xFF) << "."
                        << ((parsed.ip.dest_ip >> 8) & 0xFF) << "."
                        << (parsed.ip.dest_ip & 0xFF) << "\n";
                    std::cout << "  Protocol: " << (parsed.is_tcp ? "TCP" : "UDP") << "\n";
                    if (parsed.is_tcp)
                    {
                        std::cout << "  Src Port: " << parsed.transport.tcp.src_port
                            << ", Dst Port: " << parsed.transport.tcp.dest_port << "\n";
                        std::cout << "  TCP Flags: " << std::hex << (int)parsed.transport.tcp.flags << std::dec << "\n";
                    }
                    else
                    {
                        std::cout << "  Src Port: " << parsed.transport.udp.src_port
                            << ", Dst Port: " << parsed.transport.udp.dest_port << "\n";
                    }
                    printPayload(parsed.payload);
                    throw std::runtime_error("yes!");
                }
                else
                {
                    std::cout << "[Core] Parse error: " << parsed.error << "\n";
                }
            }
        }
    }
    API::getInstance().stop();
    return 0;
}

