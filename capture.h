#pragma once

#include <pcap.h>
#include <thread>
#include <atomic>
#include <string>
#include <vector>
#include "APIv2.h"

class Capture
{
private:
    pcap_t* handle;
    std::thread captureThread;
    std::atomic<bool> running;
    static std::mutex logMutex;
    std::string device;

    void captureLoop();

    void log(const std::string& msg) const;
public:
    Capture();
    ~Capture();

    bool startCapture();
    void stopCapture();

    inline std::string getDeviceName() const { return device; }
};