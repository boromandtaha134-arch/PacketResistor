#pragma once

#include <unordered_map>
#include <variant>
#include <stdexcept>
#include <WinSock2.h>
#include <mutex>
#include <string>
#include <queue>
#include <iostream>
#include <string_view>

#define CORE 0x01
#define INPUT 0x02
#define DISPLAY 0x03
#define CAPTURE 0x04
#define ERR_DATA 0x00

struct Request
{
	int client;
	bool displayFlag;
	bool inputFlag;
	std::string_view message;
};

class API
{
private:
	std::mutex mutex;
	static API* instance;
	inline static std::queue<Request> requests;
	API() = default;
public:
	inline static std::unordered_map<int, std::variant<const u_char*, char, bool>> dataBase
	{
		{CORE, nullptr},
		{INPUT, nullptr},
		{DISPLAY, nullptr},
		{CAPTURE, nullptr},
		{ERR_DATA, nullptr}
	};
	static API& getInstance();
	std::variant<const u_char*, char, bool> dataGetter(int source);
	void dataSender(const int destination, std::variant<const u_char*, char, bool> data);
	void pullRequest(Request& request);//the requests only can pull for core and only core can call getRequest method
	std::queue<Request> getRequest();
	~API() = default;
};
