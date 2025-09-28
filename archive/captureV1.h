#pragma once

#include <pcap.h>
#include <thread>
#include <atomic>
#include <iostream>
#include "APIv2.h"

class Capture
{
private:
    pcap_t* handle;
    std::thread captureThread;
    std::thread captureLoopThread;
    std::atomic<bool> running;
    static std::mutex logMutex;
    bool initStatus;

    void captureLoop();
    void startCapture();
    void stopCapture();

    void log(const std::string& msg) const;
public:
    Capture() = default;// using default constructor is because init need I/O and using constructor in this case is dangrous
    ~Capture();

    void captureInit();
    void startCaptureInit();
    void captureInitFinish();
};