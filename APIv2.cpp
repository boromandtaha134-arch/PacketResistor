#include "APIv2.h"

#include <iostream>

API* API::instance = nullptr;

API& API::getInstance()
{
	if (!instance)
	{
		instance = new API();
	}
	return *instance;
}

std::variant<const u_char*, char> API::dataGetter(int source)
{
	std::lock_guard<std::mutex> lock(mutex);
	auto it = dataBase.find(source);
	if (it == dataBase.end()) 
	{
		throw std::runtime_error("the id isn't match to the users list\n");
	}
	else  if (std::get<const u_char*>(it->second) == nullptr) 
	{
		std::cout << "[API]there isn't a value published\n";
	}
}

void API::dataSender(const int destination, std::variant<const u_char*, char> data)
{
	std::lock_guard<std::mutex> lock(mutex);
	auto it = dataBase.find(destination);
	if (it != dataBase.end()) 
	{
		it->second = data;
		std::cout << "[API]data set to" << destination << '\n';
	}
	else
	{
		throw std::runtime_error("the destnation not find\n");
	}
}

inline void API::pullRequest(Request& request) { requests.push(request); }

inline std::queue<Request> API::getRequest(){ return requests; }
