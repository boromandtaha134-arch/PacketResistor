#pragma once

#include <unordered_map>
#include <variant>
#include <stdexcept>
#include <WinSock2.h>
#include <mutex>
#include <string>
#include <queue>
#include <memory>

#define CORE 0x00
#define INPUT 0x01
#define DISPLAY 0x02
#define CAPTURE 0x03

struct Request
{
	bool displayFlag;
	bool inputFlag;
	std::shared_ptr<std::variant<std::string, std::vector<char*>>> message;
};

class API
{
private:
	std::mutex mutex;
	static API* instance;
	static std::queue<Request> requests;
	API() = default;
public:
	inline static std::unordered_map<int, std::variant<const u_char*, char>> dataBase
	{
		{CORE, nullptr},
		{INPUT, nullptr},
		{DISPLAY, nullptr},
		{CAPTURE, nullptr}
	};
	static API& getInstance();
	std::variant<const u_char*, char> dataGetter(int source);
	void dataSender(const int destination, std::variant<const u_char*, char> data);
	inline void pullRequest(Request& request);
	inline std::queue<Request> getRequest();
	~API() = default;
};
