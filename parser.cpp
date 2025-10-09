// parser.cpp
#include "parser.h"
#include <iostream>
#include <cstring>  // for memcpy
#include <winsock2.h>
#include <ws2tcpip.h>

// Helper functions for byte order conversion
uint16_t to_uint16(const u_char* bytes) 
{
    return ntohs(*reinterpret_cast<const uint16_t*>(bytes));
}

uint32_t to_uint32(const u_char* bytes) 
{
    return ntohl(*reinterpret_cast<const uint32_t*>(bytes));
}

void Parser::parseStream() 
{
    while (true) 
    {  // Use a flag for stopping if needed
        auto packetOpt = API::getInstance().popMessage(PARSER, MSG_PACKET);
        if (packetOpt.has_value()) 
        {
            if (packetOpt && std::holds_alternative<std::vector<u_char>>(*packetOpt))
            {
                ParsedPacket parsed = parsePacket(std::get<std::vector<u_char>>(*packetOpt));
                if (parsed.error.empty())
                {
                    API::getInstance().pushMessage({ MSG_PARSED_PACKET, CORE, parsed });
                    std::cout << "[Parser] Successfully parsed packet\n";
                }
                else
                {
                    std::cerr << "[Parser] Error parsing packet: " << parsed.error << "\n";
                }
            }
        }
    }
}

ParsedPacket Parser::parsePacket(const std::vector<u_char>& rawPacket) 
{
    ParsedPacket parsed;
    parsed.error.clear();
    parsed.payload.clear();

    if (rawPacket.size() < 14) 
    {  // Minimum Ethernet header size
        parsed.error = "Packet too small for Ethernet header";
        return parsed;
    }

    // Parse Ethernet header
    memcpy(parsed.eth.dest_mac, &rawPacket[0], 6);
    memcpy(parsed.eth.src_mac, &rawPacket[6], 6);
    parsed.eth.ethertype = to_uint16(&rawPacket[12]);

    if (parsed.eth.ethertype != 0x0800) // IPv4 only for now
    {  
        parsed.error = "Non-IPv4 packet (Ethertype: " + std::to_string(parsed.eth.ethertype) + ")";
        return parsed;
    }

    size_t ip_offset = 14;  // After Ethernet header
    if (rawPacket.size() < ip_offset + 20) // Minimum IPv4 header size
    {  
        parsed.error = "Packet too small for IPv4 header";
        return parsed;
    }

    // Parse IPv4 header
    parsed.ip.version_ihl = rawPacket[ip_offset];
    uint8_t ihl = parsed.ip.version_ihl & 0x0F;  // Internet Header Length
    if ((parsed.ip.version_ihl >> 4) != 4 || ihl < 5) {
        parsed.error = "Invalid IPv4 version or IHL";
        return parsed;
    }

    parsed.ip.tos = rawPacket[ip_offset + 1];
    parsed.ip.total_length = to_uint16(&rawPacket[ip_offset + 2]);
    parsed.ip.identification = to_uint16(&rawPacket[ip_offset + 4]);
    parsed.ip.flags_fragment_offset = to_uint16(&rawPacket[ip_offset + 6]);
    parsed.ip.ttl = rawPacket[ip_offset + 8];
    parsed.ip.protocol = rawPacket[ip_offset + 9];
    parsed.ip.header_checksum = to_uint16(&rawPacket[ip_offset + 10]);
    parsed.ip.src_ip = to_uint32(&rawPacket[ip_offset + 12]);
    parsed.ip.dest_ip = to_uint32(&rawPacket[ip_offset + 16]);

    size_t ip_header_size = ihl * 4;
    size_t transport_offset = ip_offset + ip_header_size;

    if (rawPacket.size() < transport_offset + 8) // Minimum for UDP/TCP
    {  
        parsed.error = "Packet too small for transport header";
        return parsed;
    }

    if (parsed.ip.protocol == 6) // TCP
    {  
        parsed.is_tcp = true;
        parsed.transport.tcp.src_port = to_uint16(&rawPacket[transport_offset]);
        parsed.transport.tcp.dest_port = to_uint16(&rawPacket[transport_offset + 2]);
        parsed.transport.tcp.sequence_num = to_uint32(&rawPacket[transport_offset + 4]);
        parsed.transport.tcp.ack_num = to_uint32(&rawPacket[transport_offset + 8]);
        parsed.transport.tcp.data_offset_reserved = rawPacket[transport_offset + 12];
        parsed.transport.tcp.flags = rawPacket[transport_offset + 13];
        parsed.transport.tcp.window_size = to_uint16(&rawPacket[transport_offset + 14]);
        parsed.transport.tcp.checksum = to_uint16(&rawPacket[transport_offset + 16]);
        parsed.transport.tcp.urgent_ptr = to_uint16(&rawPacket[transport_offset + 18]);

        uint8_t data_offset = (parsed.transport.tcp.data_offset_reserved >> 4) * 4;
        size_t payload_offset = transport_offset + data_offset;
        if (rawPacket.size() > payload_offset) {
            parsed.payload.assign(rawPacket.begin() + payload_offset, rawPacket.end());
        }
    }
    else if (parsed.ip.protocol == 17) // UDP
    {  
        parsed.is_tcp = false;
        parsed.transport.udp.src_port = to_uint16(&rawPacket[transport_offset]);
        parsed.transport.udp.dest_port = to_uint16(&rawPacket[transport_offset + 2]);
        parsed.transport.udp.length = to_uint16(&rawPacket[transport_offset + 4]);
        parsed.transport.udp.checksum = to_uint16(&rawPacket[transport_offset + 6]);

        size_t payload_offset = transport_offset + 8;
        if (rawPacket.size() > payload_offset) {
            parsed.payload.assign(rawPacket.begin() + payload_offset, rawPacket.end());
        }
    }
    else {
        parsed.error = "Unsupported protocol: " + std::to_string(parsed.ip.protocol);
        return parsed;
    }

    return parsed;
}

Parser::Parser() {
    parserThread = std::thread(&Parser::parseStream, this);
}

Parser::~Parser() {
    if (parserThread.joinable()) {
        parserThread.join();
    }
}