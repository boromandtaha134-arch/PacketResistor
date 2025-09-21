#include "input.h"
#include <atomic>
#include <thread>

std::atomic<bool> programRunning = true;

void dataGetter() 
{
	char key;
	std::cout << "[temprary_display]Enter something:\n";
	std::cin >> key;
	if (key == 'Q' || key == 'q')
	{
		programRunning = false;
	}
	else
	{
	
	}
}

Input::Input() 
{
	input = std::thread(dataGetter);
}

void Input::inputStop()
{
	{
		if (input.joinable())
		{
			input.join();
			std::cout << "[input]input thread clear\n";
		}
	}
}

