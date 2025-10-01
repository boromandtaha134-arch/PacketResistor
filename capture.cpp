#include "capture.h"

void packetHandler(u_char* user, const struct pcap_pkthdr* header, const u_char* pktData)
{
    std::vector<u_char> packet(pktData, pktData + header->len);
    API::getInstance().pushPacket({ packet, CORE });
    API::getInstance().pushPacket({ packet, PARSER });
}

Capture::Capture()
{
    captureThread = std::thread(&Capture::captureStream, this);
}

Capture::~Capture()
{
    if (captureThread.joinable())
    {
        captureThread.join();
    }
}

void Capture::captureStream()
{
    try
    {
        pcap_if_t* alldevs;
        std::string device;
        char errbuf[PCAP_ERRBUF_SIZE];

        if (pcap_findalldevs(&alldevs, errbuf) == -1) 
        {
            throw std::runtime_error("[Capture]error in pcap findalldevs");
        }

        if (alldevs == nullptr) 
        {
            throw std::runtime_error("No interfaces found.");
        }

        std::vector<std::string> devices;//this vector is for the object to save the devices
        std::string devsBuffer;// this string is for showing to user all devices
        int counter = 0;
        for (pcap_if_t* d = alldevs; d != nullptr; d = d->next)
        {
            ++counter;
            devices.push_back(d->name);
            devsBuffer += std::to_string(counter) + ')' + std::string(d->name) + ' ' + std::string((d->description) ? d->description : "description isn't avalable") + '\n';
        }

        devsBuffer += "choose a device:\n";

        DisplayRequest showDevicesList = {
            devsBuffer,
            CAPTURE
        };

        API::getInstance().pushDisplay(showDevicesList);

        auto userDeviceKey = API::getInstance().popInput(CAPTURE);

        device = devices[userDeviceKey.value_or('1') - '1'];

        pcap_t* handle = pcap_open_live(
            device.c_str(),   // device name
            65536,            // buffer size 
            1,                // promiscuous mode
            1000,             // timeout
            errbuf
        );

        if (handle == nullptr) 
        {
            pcap_freealldevs(alldevs);
            throw std::runtime_error("Error opening device");
        }

        if (pcap_loop(handle, 0, packetHandler, nullptr) == -1) 
        {
            std::cout << "Error during pcap_loop: " << pcap_geterr(handle);
            pcap_close(handle);
            pcap_freealldevs(alldevs);
        }

        pcap_close(handle);
        pcap_freealldevs(alldevs);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << ' ' << __FILE__ << '\n';
    }
}
