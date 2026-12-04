#include <Spider.h>

#include <chrono>
#include <exception>
#include <iostream>
#include <string_view>
#include <thread>

namespace {
using namespace std::chrono_literals;

constexpr float standingHeightMm = 20.0f;
constexpr float forwardMm = 15.0f;
constexpr int cycleDurationMs = 1000;
constexpr int gaitCycles = 3;
constexpr int tripodGait = 1;
}

int main(int argc, char* argv[])
{
    const std::string_view option = argc == 2 ? argv[1] : "";
    if (option == "--help") {
        std::cout << "Aufruf: " << argv[0] << " [--dry-run]\n"
                  << "Ohne Argument: aufstehen und automatisch " << gaitCycles
                  << " Gangzyklen vorwaerts gehen.\n";
        return 0;
    }

    const bool dryRun = option == "--dry-run";
    if (argc != 1 && !dryRun) {
        std::cerr << "Aufruf: " << argv[0] << " [--dry-run]\n";
        return 2;
    }

    try {
        SpiderLib::Spider robot;
        const auto init = dryRun ? robot.InitLegs() : robot.Init();
        if (init != PiLib::E_OK) {
            std::cerr << "Initialisierung fehlgeschlagen: " << init << '\n';
    SpiderLib::Spider robot;
    const auto init = dryRun ? robot.InitLegs() : robot.Init();
    if (init != PiLib::E_OK) {
        std::cerr << "Initialisierung fehlgeschlagen: " << init << '\n';
        return 1;
    }
    if (!dryRun) {
        std::this_thread::sleep_for(2s);
        const auto raised = robot.raiseManual();
        if (raised != PiLib::E_OK) {
            std::cerr << "Manuelles Aufstehen fehlgeschlagen: " << raised << '\n';
            return 1;
        }
        if (!dryRun) {
            std::this_thread::sleep_for(2s);
        }
        std::this_thread::sleep_for(1500ms);
    }

        // Raise updates the foot coordinates. A zero-motion cycle applies that stance.
        if (robot.Raise(standingHeightMm) != PiLib::E_OK || !robot.run(0.0f, 0.0f)) {
            std::cerr << "Standposition konnte nicht gesetzt werden.\n";
    // Keep the walking height without sending a second stand pose to the servos.
    if (robot.Raise(standingHeightMm) != PiLib::E_OK) {
        std::cerr << "Starthoehe fuer den Gang konnte nicht gesetzt werden.\n";
        return 1;
    }
    if (dryRun) {
        robot.run(0.0f, 0.0f);
        std::cout << "Trockenlauf ohne Servo-Ansteuerung. Koordinaten in LegCoordinates.csv.\n";
    }

    for (int cycle = 1; cycle <= gaitCycles; ++cycle) {
        std::cout << "Gangzyklus " << cycle << '/' << gaitCycles << '\n';
        if (!robot.run(0.0f, forwardMm, cycleDurationMs, 0.0f, tripodGait)) {
            std::cerr << "Gangzyklus abgebrochen.\n";
            return 1;
        }
        if (!dryRun) {
            std::this_thread::sleep_for(750ms);
        } else {
            std::cout << "Trockenlauf ohne Servo-Ansteuerung. Koordinaten in LegCoordinates.csv.\n";
        }

        for (int cycle = 1; cycle <= gaitCycles; ++cycle) {
            std::cout << "Gangzyklus " << cycle << '/' << gaitCycles << '\n';
            if (!robot.run(0.0f, forwardMm, cycleDurationMs, 0.0f, tripodGait)) {
                std::cerr << "Gangzyklus abgebrochen.\n";
                return 1;
            }
        }
        std::cout << "Gangsequenz abgeschlossen.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "Gangsequenz abgeschlossen.\n";
    return 0;
}
}