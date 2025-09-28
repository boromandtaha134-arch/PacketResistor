#pragma once

#include "APIv3.h"
#include <iostream>
#include <pcap.h>

class Capture
{
private:
	pcap_if_t* alldevs;
	pcap_if_t* device;
	char errbuf[PCAP_ERRBUF_SIZE];
	std::thread captureThread;
public:
	Capture();
	~Capture();
	void captureStream();
};