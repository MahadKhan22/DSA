// =====================================================================
//  main.cpp  -  command line benchmark runner
//
//  examples:
//    battleship_bench                          (all solvers, 10000 games each)
//    battleship_bench --solver tier2 --games 500
//    battleship_bench --solver tier1,tier2 --games 2000 --seed 42
//    battleship_bench --show tier3             (play 1 game and print every move)
//
//  output goes to results/games.csv (every game) and results/summary.csv
// =====================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <filesystem>
#include <cstdlib>

#include "Benchmark.h"
#include "BoardGenerator.h"
#include "Solver.h"

using namespace std;

void printUsage() {
    cout << "usage: battleship_bench [options]\n"
         << "  --solver LIST   comma separated: random,hunt,tier1,tier2,tier3,tier4 or all (default all)\n"
         << "  --games N       games per solver (default 10000)\n"
         << "  --size N        board size N x N (default 10)\n"
         << "  --seed S        base seed for the boards (default 12345)\n"
         << "  --out DIR       folder for the csv files (default results)\n"
         << "  --show KEY      play ONE game with solver KEY and print the board each move\n"
         << "  --quiet         no progress bar\n";
}

vector<string> splitComma(const string& s) {
    vector<string> out;
    string cur;
    stringstream ss(s);
    while (getline(ss, cur, ',')) if (!cur.empty()) out.push_back(cur);
    return out;
}

// --show mode. mostly for debugging, and to show the prof without the gui
void showOneGame(const string& key, int n, unsigned int seed, int gameIndex) {
    Solver* s = makeSolver(key);
    if (!s) { cout << "unknown solver " << key << endl; return; }
    Board board = makeBoardForGame(n, seed, gameIndex);
    s->reset(n, STANDARD_FLEET, (seed + gameIndex) * 7919u + 13u);

    cout << "hidden board (S = ship):\n";
    board.print(cout, true);

    int moves = 0;
    while (!board.allSunk() && moves < n * n) {
        int cell = s->nextShot();
        ShotResult res = board.fire(cell);
        s->feedback(cell, res);
        moves++;
        cout << "\nshot " << moves << ": (" << rowOf(cell, n) << "," << colOf(cell, n) << ") -> "
             << (res.hit ? "HIT" : "miss");
        if (res.sunk) cout << "  SUNK " << shipName(res.sunkShipId);
        cout << "\n   " << s->debugInfo() << "\n";
        board.print(cout, false);
    }
    cout << "\n" << key << " finished in " << board.getShotsFired() << " shots\n";
    delete s;
}

int main(int argc, char** argv) {
    vector<string> solvers = allSolverKeys();
    int games = 10000;
    int n = 10;
    unsigned int seed = 12345;
    string outDir = "results";
    string showKey = "";
    bool quiet = false;

    // super basic arg parsing
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if ((a == "--solver" || a == "-s") && i + 1 < argc) {
            string v = argv[++i];
            if (v == "all") solvers = allSolverKeys();
            else solvers = splitComma(v);
        } else if ((a == "--games" || a == "-g") && i + 1 < argc) {
            games = atoi(argv[++i]);
        } else if (a == "--size" && i + 1 < argc) {
            n = atoi(argv[++i]);
        } else if (a == "--seed" && i + 1 < argc) {
            seed = (unsigned int)strtoul(argv[++i], nullptr, 10);
        } else if (a == "--out" && i + 1 < argc) {
            outDir = argv[++i];
        } else if (a == "--show" && i + 1 < argc) {
            showKey = argv[++i];
        } else if (a == "--quiet") {
            quiet = true;
        } else if (a == "--help" || a == "-h") {
            printUsage();
            return 0;
        } else {
            cout << "unknown argument: " << a << "\n";
            printUsage();
            return 1;
        }
    }

    if (n < 5) {
        cout << "board has to be at least 5x5 (the carrier is 5 long)\n";
        return 1;
    }

    if (!showKey.empty()) {
        showOneGame(showKey, n, seed, 0);
        return 0;
    }

    for (auto& k : solvers) {
        Solver* test = makeSolver(k);
        if (!test) { cout << "unknown solver: " << k << "\n"; return 1; }
        delete test;
    }

    filesystem::create_directories(outDir);
    string gamesPath = outDir + "/games.csv";
    string summaryPath = outDir + "/summary.csv";
    ofstream csv(gamesPath);
    if (!csv) { cout << "cant open " << gamesPath << "\n"; return 1; }
    Benchmark::writeCsvHeader(csv);

    cout << "Battleship benchmark: " << games << " games per solver, board " << n << "x" << n
         << ", base seed " << seed << "\n";
    if (n * n > 128) cout << "(note: board > 128 cells, tier3/tier4 will fall back to tier2 weights)\n";

    Benchmark bench(n, seed);
    vector<Summary> sums;
    for (auto& k : solvers) {
        sums.push_back(bench.runSolver(k, games, &csv, !quiet));
    }
    csv.close();

    Benchmark::printSummaryTable(sums);
    Benchmark::writeSummaryCsv(summaryPath, sums);
    cout << "\nsaved: " << gamesPath << "\n       " << summaryPath << "\n";
    return 0;
}
