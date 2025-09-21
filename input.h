#pragma once

#include "capture.h"
#include "APIv2.h"
#include <iostream>

extern std::atomic<bool> programRunning;

void dataGetter();

class Input
{
private:
	std::thread input;
public:
	Input();

	void inputStop();
};
