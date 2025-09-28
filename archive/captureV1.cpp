#include "capture.h"

std::mutex Capture::logMutex;

void packetHandler(u_char* user, const struct pcap_pkthdr* header, const u_char* pktData) 
{
    API::getInstance().dataSender(CORE, pktData);
}

void Capture::captureInit()
{
    try
    {
        pcap_if_t* alldevs;
        char errbuf[PCAP_ERRBUF_SIZE];

        if (pcap_findalldevs(&alldevs, errbuf) == -1)
        {
            throw std::runtime_error("No valid network device found");
        }

        std::string devs;
        std::vector<char*> devsBuffer;
        for (pcap_if_t* d = alldevs; d != nullptr; d = d->next)
        {
            devs += d->name + std::string(":") + d->description + std::string("\n");
            devsBuffer.push_back(d->name);
        }

        if (devs.empty())
        {
            pcap_freealldevs(alldevs);
            log("No devices found");
            throw std::runtime_error("No network devices available");
        }

        Request showDevs = {
            CAPTURE,
            true,
            false,
            devs
        };
        API::getInstance().pullRequest(showDevs);

        Request devcieChoise = {
            CAPTURE,
            true,
            true,
            "please choose a device:\n"
        };
        API::getInstance().pullRequest(devcieChoise);

        char* pickedDevice = nullptr;
        auto result = API::getInstance().dataGetter(CAPTURE);
        while (!pickedDevice)
        {
            result = API::getInstance().dataGetter(CAPTURE);
            if (auto key = std::get_if<char>(&result))
            {
                pickedDevice = devsBuffer[*key - '0'];
            } 
        }

        handle = pcap_open_live(pickedDevice, 65536, 1, 1000, errbuf);
        if (!handle)
        {
            std::cout << "[capture]Error opening device " << pickedDevice << ": " << errbuf;
            pcap_freealldevs(alldevs);
            throw std::runtime_error("Failed to open Npcap handle");
        }


        pcap_freealldevs(alldevs);
        std::cout << "[cpature]Capture initialized on device: " << pickedDevice;
        initStatus = true;
        API::getInstance().dataSender(CORE, initStatus);

        startCapture();
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << ' ' << __FILE__ << ' ' << __LINE__ << '\n';
    }
}

Capture::~Capture() 
{
    captureInitFinish();
    if (running) 
    {
        stopCapture();
    }
    if (handle) 
    {
        pcap_close(handle);
    }
    log("Capture destructor called");
}


void Capture::startCaptureInit() 
{ 
    captureThread = std::thread(&Capture::captureInit, this);
}

void Capture::captureInitFinish()
{
    if (captureThread.joinable())
    {
        captureThread.join();
    }
}

void Capture::startCapture()
{
    if (running)
    {
        log("Capture already running");
    }

    running = true;
    captureLoopThread = std::thread(&Capture::captureLoop, this);
}



void Capture::stopCapture() 
{
    if (!running) 
    {
        log("Capture not running");
        return;
    }

    running = false;
    pcap_breakloop(handle);
    if (captureLoopThread.joinable()) 
    {
        captureLoopThread.join(); 
    }
    log("Capture stopped");
}

void Capture::captureLoop() 
{
    log("Capture loop started");
    if (pcap_loop(handle, 0, packetHandler, nullptr) == -1) 
    {
        log("Error in pcap_loop: " + std::string(pcap_geterr(handle)));
    }
    log("Capture loop ended");
}


void Capture::log(const std::string& msg) const 
{
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[Capture] " << msg << '\n';
}