#include "LegControl.h"

#include <exception>
#include <iostream>
#include <string>
#include <string_view>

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

    std::string input;
    if (argc == firstArgument) {
        std::cout << "Bein (1-6): ";
        std::getline(std::cin, input);
    } else if (argc == firstArgument + 1) {
        input = argv[firstArgument];
    }

    if (input.size() != 1 || input.front() < '1' || input.front() > '6') {
        std::cerr << "Bitte eine Beinnummer von 1 bis 6 eingeben.\n";
        printUsage();
        return 2;
    }

    try {
        moveLeg(input.front() - '0', dryRun);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
