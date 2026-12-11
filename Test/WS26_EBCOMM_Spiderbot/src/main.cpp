#include <Spider.h>
#include <Utils.h>
#include <iostream>
#include <string>

using namespace PiLib;
using namespace SpiderLib;

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "stand";
    if (mode != "stand" && mode != "walk" && mode != "simulate") {
        std::cerr << "Usage: roboter [stand|walk|simulate]\n";
        return 2;
    }
    Spider spider;
    ErrorCode err = mode == "simulate" ? spider.InitLegs() : spider.Init();
    if (err != E_OK) {
        std::cerr << "Initialization failed: " << err << "\n";
        return 1;
    }
    if (mode == "simulate") {
        err = spider.raiseManual();
    } else {
        Utils::delay_ms(1500);
        err = spider.raiseManual();
    }
    if (err != E_OK) {
        std::cerr << "Stand failed: " << err << "\n";
        return 1;
    }
    if (mode == "walk" || mode == "simulate") {
        if (!spider.run(0, 10, 9000)) {
            std::cerr << "Walking failed: invalid target or servo communication error\n";
            return 1;
        }
    }
    for (const auto& p : spider.LegCoordinates())
        std::cout << p.X() << ", " << p.Y() << ", " << p.Z() << "\n";
    std::cout << "Completed. Coordinates are commanded, not measured.\n";
}
