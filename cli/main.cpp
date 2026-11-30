/*
  AlpX, an open-source command-line tool for interfacing with the ALPS library
  Copyright (C) 2026 Stefano De Angelis

  AlpX is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  AlpX is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <chrono>
#include <exception>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "alps/fits.h"
#include "engine.h"

using namespace ALPS;

int main()
{
    std::cout << "AlpX Copyright (C) 2026 Stefano De Angelis" << '\n';

    Engine engine = {};

    std::string cmd;
    std::string token;
    while (std::getline(std::cin, cmd))
    {
        token.clear();
        std::istringstream iss(cmd);
        iss >> token;

        if (token == "quit" || token == "exit") { break; }

        else if (token == "open")
        {
            Path path;

            if (!(iss >> path))
            {
                std::cerr << "\033[38;5;208mUsage: open <path>\033[0m\n";
                continue;
            }

            try
            {
                auto start = std::chrono::steady_clock::now();
                engine.open_fits(path);
                engine.load_fits();
                auto end = std::chrono::steady_clock::now();

                float elapsed = std::chrono::duration<float, std::milli>(end - start).count();
                std::cout << "\033[32mOpened FITS file in " << elapsed << " ms\033[0m\n";
            }
            catch(const std::exception& e)
            {
                std::cerr << "\033[31mError: " << e.what() << "\033[0m\n";
            }
        }

        else if (token == "close")
        {
            engine.close_fits();
        }

        else if (token == "header")
        {
            if (!engine.has_open_fits())
            {
                std::cerr << "\033[31mNo FITS file is currently open!\033[0m\n";
                continue;
            }

            for (const FitsCard& card : engine.fits().header().cards())
            {
                std::cout << card.keyword() << " = " << card.value() << '\n';
            }
        }

        else if (token == "help")
        {
            std::cout
                << "COMMANDS:\n"
                << "    help                Displays this help message\n"
                << "    open <path>         Opens a FITS file\n"
                << "    close               Closes the current file\n"
                << "    header              Displays the FITS header\n"
                << "    quit, exit          Exits AlpX\n";
        }

        else
        {
            std::cout << "\033[31mUnrecognized command \'" << cmd << "\'.\033[0m\n";
        }
    }

    return 0;
}