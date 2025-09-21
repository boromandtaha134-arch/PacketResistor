#pragma once

#include <pcap.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>
#include <stdexcept>
#include <iostream>

#include "APIv2.h"

#define CAPTURE 0x02

class CaptureApiInit : public API::Observer
{
public:
    CaptureApiInit(API::ResultManager& rm) : Observer(rm) {}

    void inputValue(const char key) override
    {
        std::cout << "[API_test]key successfuly deliverd to capture\n";
        resultManager.addResult(CAPTURE, key);
    }

    void onPacketReceived(const u_char* packet) override { ; }

    void deviceBuffer(const char* name, const char* description) override { ; }
};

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