#pragma once

#include "APIv4.h"
#include <iostream>
#include <pcap.h>

class Capture
{
private:
	std::thread captureThread;
public:
	Capture();
	~Capture();
	void captureStream();
};