#include "APIv2.h"

#define PRINT_TYPE(x) typeid(x).name()

API* API::instance = nullptr;

API& API::getInstance()
{
	if (!instance)
	{
		instance = new API();
	}
	return *instance;
}

std::variant<const u_char*, char, bool> API::dataGetter(int source)
{
	try
	{
		std::lock_guard<std::mutex> lock(mutex);
		auto it = dataBase.find(source);
		auto data = it->second;
		/*filtering for u_char* */
		if (it == dataBase.end())
		{
			throw std::runtime_error("the id isn't match to the users list\n");
			return dataBase[ERR_DATA];
		}
		else if (auto r = std::get_if<const u_char*>(&data))
		{
			if(r == nullptr)
			{
				return dataBase[ERR_DATA];
			}
		}
		else
		{
			return  data;
		}
		return dataBase[ERR_DATA];
	}
	catch(const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << ' ' << __FILE__ << ' ' << __LINE__ << '\n';
	}
}

void API::dataSender(const int destination, std::variant<const u_char*, char, bool> data)
{
	try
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
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << ' ' << __FILE__ << __LINE__ << '\n';
	}
}

void API::pullRequest(Request& request) {
	std::lock_guard<std::mutex> lock(mutex);
	requests.push(request);
}

std::queue<Request> API::getRequest()
{
	std::lock_guard<std::mutex> lock(mutex);
	if (!requests.empty())
	{
		auto requestsSaver = requests;//a temporary variable to store the requests to send the full requests to core and pop the front of API queue
		requests.pop();
		return requestsSaver;
	}
	return requests;
}
