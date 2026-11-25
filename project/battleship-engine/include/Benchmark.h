#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>
#include <fstream>
#include "Solver.h"

// one row of the csv
struct GameRecord {
    std::string solver;
    int game;
    unsigned int seed;
    int n;
    int shots;
    double totalUs;       // total solver time for the game (microseconds)
    double avgUsPerMove;
    double maxUsMove;     // slowest single move
    size_t memBytes;      // solver's memory estimate at the end of the game
    bool valid;           // false if the solver wasted shots / didnt finish
};

// summary for one solver over all its games
struct Summary {
    std::string solver;
    int games = 0;
    double mean = 0, median = 0, stddev = 0;
    int minShots = 0, maxShots = 0;
    double avgUsPerMove = 0;
    double avgMemBytes = 0;
    int invalidGames = 0;
};

// ---------------------------------------------------------------
// the simulation harness (section 2 of the proposal)
// used in: main.cpp (cli benchmark), gui_main.cpp (stats tab), tests
// ---------------------------------------------------------------
class Benchmark {
public:
    Benchmark(int n, unsigned int baseSeed);

    // plays board #gameIndex start to finish with solver s.
    // timing only covers the solver (nextShot + feedback), not Board::fire
    GameRecord playOneGame(Solver* s, int gameIndex);

    // runs `games` games for one solver key. if csv != nullptr every game is
    // written as a row. progress = print a little progress bar
    Summary runSolver(const std::string& key, int games, std::ofstream* csv, bool progress);

    static Summary summarize(const std::string& solver, const std::vector<GameRecord>& recs);
    static void writeCsvHeader(std::ofstream& out);
    static void writeCsvRow(std::ofstream& out, const GameRecord& r);
    static void printSummaryTable(const std::vector<Summary>& sums);
    static void writeSummaryCsv(const std::string& path, const std::vector<Summary>& sums);

private:
    int n;
    unsigned int baseSeed;
};

#endif
