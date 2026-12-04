#include <Spider.h>
#include <bcm2835.h>
#include "LegControl.h"

#include <exception>
#include <iostream>
#include <string>
#include <string_view>

using namespace PiLib;
using namespace SpiderLib;

int main(int argc, char* argv[])
{
    const bool dryRun = argc > 1 && std::string_view(argv[1]) == "--dry-run";
    const int firstArgument = dryRun ? 2 : 1;
    const auto printUsage = [&] {
        std::cout << "Aufruf: " << argv[0] << " [--dry-run] [1-6]\n"
                  << "1 vorne links, 2 Mitte links, 3 hinten links\n"
                  << "4 vorne rechts, 5 Mitte rechts, 6 hinten rechts\n";
    };

    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        printUsage();
        return 0;
    }

    if (argc > firstArgument + 1) {
        printUsage();
        return 2;
    }

    try {
        // Lukas: Beinauswahl und Bewegung.
        const auto controlLeg = [&]() -> int {
            std::string input;
            if (argc == firstArgument) {
                std::cout << "Bein (1-6): ";
                std::getline(std::cin, input);
            } else {
                input = argv[firstArgument];
            }

            if (input.size() != 1 || input.front() < '1' || input.front() > '6') {
                std::cerr << "Bitte eine Beinnummer von 1 bis 6 eingeben.\n";
                printUsage();
                return 2;
            }

            moveLeg(input.front() - '0', dryRun);
            return 0;
        };

        // Dry-run: keine Initialisierung oder Aufstehbewegung.
        if (dryRun) {
            return controlLeg();
        }

        // Arthur: Initialisierung und Aufstehen.
        Spider Spider;
        if (Spider.Init() == E_OK) {
            delay(2000);
            Spider.raiseManual();

            // Arthur: Beinpositionen nach dem Aufstehen ausgeben.
            for (int i = 0; i < 6; ++i) {
                std::cout << "legPosition " << i + 1 << ": "
                          << Spider.LegCoordinates()[i].X() << ", "
                          << Spider.LegCoordinates()[i].Y() << ", "
                          << Spider.LegCoordinates()[i].Z() << std::endl;
            }

            // Erst nach erfolgreichem Aufstehen: Lukas' Beinbewegung.
            return controlLeg();
        }

        std::cerr << "Spider.Init() fehlgeschlagen.\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
