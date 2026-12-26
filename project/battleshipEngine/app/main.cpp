// =====================================================================
// main.cpp - the command line program (battleship_bench)
//
// Examples:
//   battleship_bench                              all solvers, 10000 games each
//   battleship_bench --solver tier2 --games 500
//   battleship_bench --solver tier1,tier2 --seed 42
//   battleship_bench --show tier3                 play one game, print every move
//
// The results are saved in results/games.csv and results/summary.csv
// =====================================================================

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Benchmark.h"
#include "BoardGenerator.h"
#include "Solver.h"

using namespace std;

void printHelp() {
    cout << "Options:\n";
    cout << "  --solver LIST   random,hunt,tier1,tier2,tier3 or all (default: all)\n";
    cout << "  --games N       games per solver (default: " << GAMES_PER_SOLVER << ")\n";
    cout << "  --seed S        base seed for the boards (default: " << BASE_SEED << ")\n";
    cout << "  --show SOLVER   play one game and print the board after every shot\n";
}

// Splits "tier1,tier2" into a list with "tier1" and "tier2".
vector<string> splitAtCommas(const string& text) {
    vector<string> parts;
    string part;
    stringstream stream(text);
    while (getline(stream, part, ',')) {
        parts.push_back(part);
    }
    return parts;
}

bool isKnownSolver(const string& key) {
    for (const string& knownKey : allSolverKeys()) {
        if (key == knownKey) {
            return true;
        }
    }
    return false;
}

// Plays one game and prints every move.
void showOneGame(const string& key, unsigned int seed) {
    Solver* solver = makeSolver(key);
    Board board = makeBoardForGame(seed, 0);
    solver->reset(solverSeedForGame(seed, 0));

    cout << "The hidden board (S = ship):\n";
    board.print(true);

    while (!board.allSunk()) {
        int cell = solver->nextShot();
        ShotResult result = board.fire(cell);
        solver->feedback(cell, result);

        cout << "\nShot " << board.getShotsFired() << ": " << cellName(cell);
        if (result.sunk) {
            cout << " - sank the " << FLEET_NAMES[result.sunkShip] << "\n";
        } else if (result.hit) {
            cout << " - hit\n";
        } else {
            cout << " - miss\n";
        }
        cout << solver->statusText() << "\n";
        board.print(false);
    }

    cout << "\n" << key << " finished in " << board.getShotsFired() << " shots\n";
    delete solver;
}

// Plays many games with every solver in the list and saves the results.
void runBenchmark(const vector<string>& solverKeys, unsigned int seed, int games) {
    filesystem::create_directories("results");
    ofstream gamesFile("results/games.csv");
    writeGamesHeader(gamesFile);

    cout << "Playing " << games << " games per solver, base seed " << seed << "\n";
    vector<Summary> summaries;
    for (const string& key : solverKeys) {
        summaries.push_back(runSolver(key, seed, games, gamesFile));
    }

    printSummaryTable(summaries);
    writeSummaryFile("results/summary.csv", summaries);
    cout << "\nSaved results/games.csv and results/summary.csv\n";
}

// argc = how many words were typed, argv = the words.
// argv[0] is the name of the program, so the options start at argv[1].
int main(int argc, char** argv) {
    vector<string> solverKeys = allSolverKeys();
    int games = GAMES_PER_SOLVER;
    unsigned int seed = BASE_SEED;
    string solverToShow = "";

    // options come in pairs: the name of the option, then its value
    for (int i = 1; i < argc; i += 2) {
        string option = argv[i];
        if (i + 1 >= argc) {        // there is no value after it, for example --help
            printHelp();
            return 0;
        }
        string value = argv[i + 1];

        if (option == "--solver") {
            if (value != "all") {
                solverKeys = splitAtCommas(value);
            }
        } else if (option == "--games") {
            games = stoi(value);
        } else if (option == "--seed") {
            seed = stoul(value);
        } else if (option == "--show") {
            solverToShow = value;
            solverKeys = {value};
        } else {
            cout << "Unknown option: " << option << "\n";
            printHelp();
            return 1;
        }
    }

    // check for typing mistakes in the solver names
    for (const string& key : solverKeys) {
        if (!isKnownSolver(key)) {
            cout << "Unknown solver: " << key << "\n";
            printHelp();
            return 1;
        }
    }

    if (solverToShow != "") {
        showOneGame(solverToShow, seed);
    } else {
        runBenchmark(solverKeys, seed, games);
    }
    return 0;
}
