#pragma once

#include "APIv3.h"
#include "packetHeaders.h"
#include <thread>


class Parser {
private:
    std::thread parserThread;
    void parseStream();
    ParsedPacket parsePacket(const std::vector<u_char>& rawPacket);

public:
    Parser();
    ~Parser();
};