#pragma once

#include <cstdint>  // for uint8_t, uint16_t, etc.
#include <string>
#include <vector>
#include <WinSock2.h>

// Struct for parsed Ethernet header
struct EthernetHeader {
    uint8_t dest_mac[6];
    uint8_t src_mac[6];
    uint16_t ethertype;
};

// Struct for parsed IPv4 header
struct IPv4Header {
    uint8_t version_ihl;
    uint8_t tos;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_fragment_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t header_checksum;
    uint32_t src_ip;
    uint32_t dest_ip;
};

// Struct for parsed TCP header
struct TCPHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint32_t sequence_num;
    uint32_t ack_num;
    uint8_t data_offset_reserved;
    uint8_t flags;
    uint16_t window_size;
    uint16_t checksum;
    uint16_t urgent_ptr;
};

// Struct for parsed UDP header
struct UDPHeader {
    uint16_t src_port;
    uint16_t dest_port;
    uint16_t length;
    uint16_t checksum;
};

// Comprehensive ParsedPacket struct
struct ParsedPacket
{
    int client;
    EthernetHeader eth;
    IPv4Header ip;
    union {
        TCPHeader tcp;
        UDPHeader udp;
    } transport;
    bool is_tcp;  // Flag to indicate TCP or UDP
    std::vector<u_char> payload;  // Remaining data after headers
    std::string error;  // Any parsing error message
};