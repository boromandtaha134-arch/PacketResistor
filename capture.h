#pragma once

#include "APIv3.h"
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