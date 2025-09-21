#include "APIv2.h"
#include "input.h"
#include "capture.h"

int main() {
    try {
        Input input;
        Capture capture;

        capture.startCapture();

        while (programRunning)
        {

            auto data = API::getInstance().dataGetter(CORE);
            std::cout << "[temporary_display]" << std::get<const u_char*>(data);
        }

        capture.stopCapture();
        input.inputStop();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}

