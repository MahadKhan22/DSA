#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <fstream>
#include <string>
#include <vector>
#include "Solver.h"

// =====================================================================
// Benchmark = plays many games and measures how good and how fast a solver is.
// Used by the command line program and by the Statistics tab of the GUI.
// =====================================================================

// The result of one game (one row of games.csv).
struct GameRecord {
    std::string solver;
    int gameNumber = 0;
    unsigned int seed = 0;
    int shots = 0;
    double totalTime = 0;           // microseconds the solver was thinking
    double timePerMove = 0;         // microseconds
    size_t memoryBytes = 0;
};

// The averages of one solver over all its games (one row of summary.csv).
struct Summary {
    std::string solver;
    int games = 0;
    double meanShots = 0;
    double medianShots = 0;
    double timePerMove = 0;         // microseconds
    double memoryBytes = 0;
};

// Plays one whole game and returns the result.
GameRecord playOneGame(Solver* solver, unsigned int baseSeed, int gameNumber);

// Plays many games with one solver and writes every game to the csv file.
Summary runSolver(const std::string& key, unsigned int baseSeed, int games, std::ofstream& csvFile);

// Calculates the averages of a list of games.
Summary summarize(const std::string& solver, const std::vector<GameRecord>& records);

void writeGamesHeader(std::ofstream& csvFile);
void writeSummaryFile(const std::string& path, const std::vector<Summary>& summaries);
void printSummaryTable(const std::vector<Summary>& summaries);

#endif
