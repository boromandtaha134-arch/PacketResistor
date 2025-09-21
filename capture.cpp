#include "capture.h"

std::mutex Capture::Capture::logMutex;

void packetHandler(u_char* user, const struct pcap_pkthdr* header, const u_char* pktData) 
{
    API::getInstance().dataSender(CORE, pktData);
}

Capture::Capture::Capture()
{
    pcap_if_t* alldevs;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (pcap_findalldevs(&alldevs, errbuf) == -1) 
    {
        throw std::runtime_error("No valid network device found");
    }

    std::vector<char*> devs;
    for (pcap_if_t* d = alldevs; d != nullptr; d = d->next) 
    {
        devs.push_back(d->name);
    }
    
    if (devs.empty())
    {
        pcap_freealldevs(alldevs);
        log("No devices found");
        throw std::runtime_error("No network devices available");
    }

    char* pickedDevice = nullptr;
    Request showDevs = {
        true,
        false,
        std::make_shared<std::variant<std::string, std::vector<char*>>>(devs)
    };
    Request chosingRequest = {
    true,
    true,
    std::make_shared<std::variant<std::string, std::vector<char*>>>(std::string("chose a device:"))
    };
    API::getInstance().pullRequest(showDevs);
    API::getInstance().pullRequest(chosingRequest);
    while (!pickedDevice)
    {
        if ()
        {
            continue;
        }
        const auto& [name, value] = updateResults[updateResults.size() - 1];
        {
            if (value.type() == typeid(char) && name == CAPTURE)
            {
                if (std::isdigit(c))
                {
                    int index = c - '0';
                    if (index >= 0 && index < devs.size())
                    {
                        pickedDevice = devs[index - 1];
                    }
                }
            }
        }
    }

    if (!pickedDevice)
    {
        pickedDevice = devs[0]; 
        log("No user input received, using default device: " + std::string(pickedDevice));
    }

    handle = pcap_open_live(pickedDevice, 65536, 1, 1000, errbuf);
    if (!handle)
    {
        log("Error opening device " + device + ": " + errbuf);
        pcap_freealldevs(alldevs);
        throw std::runtime_error("Failed to open Npcap handle");
    }


    pcap_freealldevs(alldevs);
    log("Capture initialized on device: " + device);
}

Capture::Capture::~Capture() 
{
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

bool Capture::Capture::startCapture() 
{
    if (running) 
    {
        log("Capture already running");
        return false;
    }

    running = true;
    captureThread = std::thread(&Capture::Capture::captureLoop, this);
    log("Capture started on thread");
    return true;
}

void Capture::Capture::stopCapture() 
{
    if (!running) 
    {
        log("Capture not running");
        return;
    }

    running = false;
    pcap_breakloop(handle);
    if (captureThread.joinable()) 
    {
        captureThread.join(); 
    }
    log("Capture stopped");
}

void Capture::Capture::captureLoop() 
{
    log("Capture loop started");
    if (pcap_loop(handle, 0, packetHandler, nullptr) == -1) 
    {
        log("Error in pcap_loop: " + std::string(pcap_geterr(handle)));
    }
    log("Capture loop ended");
}


void Capture::Capture::log(const std::string& msg) const 
{
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "[Capture] " << msg << std::endl;
}