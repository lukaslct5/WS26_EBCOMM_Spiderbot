#include <Spider.h>

#include <chrono>
#include <iostream>
#include <string_view>
#include <thread>

namespace {
using namespace std::chrono_literals;

constexpr float forwardMm = 30.0f;      // Horizontale auslenkung bis max. 35
constexpr int cycleDurationMs = 1200;   // Geschwindigkeit der Gangzyklen in ms - 500, 1000, 1200 (standard), 2000, 30000
constexpr int gaitCycles = 10;          // Anzahl der Zyklen
constexpr int tripodGait = 1;           //Gangart - 1 = Tripod (abwechseln) , 2 = Wave (nacheinander)
}

int main(int argc, char* argv[])
{
    const std::string_view option = argc == 2 ? argv[1] : "";
    if (option == "--help") {
        std::cout << "Aufruf: " << argv[0] << " [--dry-run|--stand|--test-middle]\n"
                  << "Ohne Argument: aufstehen und automatisch " << gaitCycles
                  << " Gangzyklen vorwaerts gehen.\n";
        return 0;
    }

    const bool dryRun = option == "--dry-run";
    const bool standOnly = option == "--stand";
    const bool middleTest = option == "--test-middle";
    if (argc != 1 && !dryRun && !standOnly && !middleTest) {
        std::cerr << "Aufruf: " << argv[0] << " [--dry-run|--stand|--test-middle]\n";
        return 2;
    }

    SpiderLib::Spider robot;
    const auto init = dryRun ? robot.InitLegs() : robot.Init();
    if (init != PiLib::E_OK) {
        std::cerr << "Initialisierung fehlgeschlagen: " << init << '\n';
        return 1;
    }
    if (!dryRun) {
        std::this_thread::sleep_for(2s);
    }

    const auto raised = robot.raiseManual(dryRun);
    if (raised != PiLib::E_OK) {
        std::cerr << "Manuelles Aufstehen fehlgeschlagen: " << raised << '\n';
        return 1;
    }
    if (standOnly) return 0;
    if (middleTest) {
        const auto err = robot.TestMiddleLegs();
        if (err != PiLib::E_OK) std::cerr << "Beintest fehlgeschlagen: " << err << '\n';
        return err == PiLib::E_OK ? 0 : 1;
    }
    if (!dryRun) std::this_thread::sleep_for(1s);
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
    }
    std::cout << "Gangsequenz abgeschlossen.\n";
    return 0;
}
