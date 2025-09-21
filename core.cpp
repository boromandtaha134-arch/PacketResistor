#include "APIv2.h"
#include "input.h"
#include "capture.h"
#include <iostream>

#define CORE 0x00

class MainApiInit : public API::Observer 
{
public:
    MainApiInit(API::ResultManager& rm) : Observer(rm) {}

    void onPacketReceived(const u_char* packet)override 
    {
        std::cout << "[API_test]packet successfuly deliverd to core\n";
        std::cout << packet << '\n';
        resultManager.addResult(CORE, std::make_shared<const u_char*>(packet));

    }

    void deviceBuffer(const char* name, const char* description) override
    {
        API::DevsInfo devsInfo;
        devsInfo.name = name;
        devsInfo.description = description;
        std::cout << "[API_test]device infos successfuly delivered to core\n";
        resultManager.addResult(CORE, std::make_shared<API::DevsInfo>(devsInfo));
    }

    void inputValue(const char input) override { ; }
};

int main() {
    try {
        Input input;
        API::ResultManager resultManager;
        auto mainRegistered = std::make_shared<MainApiInit>(resultManager);
        API::API::getInstance().registerObserver(mainRegistered);

        Capture capture;

        capture.startCapture();

        while (programRunning)
        {
            const auto& results = resultManager.getResults();
            if (results.empty())
            {
                std::cout << "[core]no data recieved\n";
            }

            for (const auto& [name, value] : results) {
                if (value.type() == typeid(std::string)) {
                    std::cout << name << ": " << std::any_cast<std::string>(value) << '\n';
                }
                else if (value.type() == typeid(int)) {
                    std::cout << name << ": " << std::any_cast<int>(value) << '\n';
                }
            }
            resultManager.clearResults();
        }

        capture.stopCapture();
        input.inputStop();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}

