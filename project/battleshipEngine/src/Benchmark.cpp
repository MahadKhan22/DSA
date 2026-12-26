#include "Benchmark.h"
#include "BoardGenerator.h"

#include <algorithm>
#include <cstdio>
#include <iostream>

using namespace std;

// ---------------------------------------------------------------------
// playing games
// ---------------------------------------------------------------------

GameRecord playOneGame(Solver* solver, unsigned int baseSeed, int gameNumber) {
    Board board = makeBoardForGame(baseSeed, gameNumber);
    solver->reset(solverSeedForGame(baseSeed, gameNumber));

    double totalTime = 0;
    while (!board.allSunk()) {
        double start = currentTimeInMicroseconds();
        int cell = solver->nextShot();
        totalTime += currentTimeInMicroseconds() - start;

        // the board's work is not part of the solver's time
        ShotResult result = board.fire(cell);

        start = currentTimeInMicroseconds();
        solver->feedback(cell, result);
        totalTime += currentTimeInMicroseconds() - start;
    }

    GameRecord record;
    record.solver = solver->name();
    record.gameNumber = gameNumber;
    record.seed = baseSeed + gameNumber;
    record.shots = board.getShotsFired();
    record.totalTime = totalTime;
    record.timePerMove = totalTime / record.shots;
    record.memoryBytes = solver->memoryBytes();
    return record;
}

// Draws something like:  tier2  [########            ] 40%
// "\r" goes back to the start of the line, so the next bar is drawn over this one.
void printProgressBar(const string& key, int gamesDone, int totalGames) {
    const int BAR_LENGTH = 20;
    int percent = 100.0 * gamesDone / totalGames;
    int filled = BAR_LENGTH * percent / 100;

    string bar = string(filled, '#') + string(BAR_LENGTH - filled, ' ');
    cout << "\r" << key << "\t[" << bar << "] " << percent << "%" << flush;
}

Summary runSolver(const string& key, unsigned int baseSeed, int games, ofstream& csvFile) {
    Solver* solver = makeSolver(key);
    vector<GameRecord> records;

    for (int game = 0; game < games; game++) {
        GameRecord record = playOneGame(solver, baseSeed, game);
        records.push_back(record);

        csvFile << record.solver << "," << record.gameNumber << "," << record.seed << ","
                << record.shots << "," << record.totalTime << "," << record.timePerMove << ","
                << record.memoryBytes << "\n";

        // update the bar after every 100 games, and at the end
        if ((game + 1) % 100 == 0 || game + 1 == games) {
            printProgressBar(key, game + 1, games);
        }
    }
    cout << "\n";

    delete solver;
    return summarize(key, records);
}

// ---------------------------------------------------------------------
// calculating the averages
// ---------------------------------------------------------------------

Summary summarize(const string& solver, const vector<GameRecord>& records) {
    Summary summary;
    summary.solver = solver;
    summary.games = records.size();
    if (records.empty()) {
        return summary;
    }

    vector<int> shots;
    double totalShots = 0;
    double totalTimePerMove = 0;
    double totalMemory = 0;
    for (const GameRecord& record : records) {
        shots.push_back(record.shots);
        totalShots += record.shots;
        totalTimePerMove += record.timePerMove;
        totalMemory += record.memoryBytes;
    }

    int games = records.size();
    summary.meanShots = totalShots / games;
    summary.timePerMove = totalTimePerMove / games;
    summary.memoryBytes = totalMemory / games;

    // median = the middle value after sorting
    sort(shots.begin(), shots.end());
    int middle = games / 2;
    if (games % 2 == 1) {
        summary.medianShots = shots[middle];
    } else {
        // even number of games: the average of the two middle values
        summary.medianShots = (shots[middle - 1] + shots[middle]) / 2.0;
    }
    return summary;
}

// ---------------------------------------------------------------------
// writing the results
// ---------------------------------------------------------------------

void writeGamesHeader(ofstream& csvFile) {
    csvFile << "solver,game,seed,shots,total_us,avg_us_per_move,mem_bytes\n";
}

void writeSummaryFile(const string& path, const vector<Summary>& summaries) {
    ofstream file(path);
    file << "solver,games,mean,median,avg_us_per_move,avg_mem_bytes\n";
    for (const Summary& summary : summaries) {
        file << summary.solver << "," << summary.games << "," << summary.meanShots << ","
             << summary.medianShots << "," << summary.timePerMove << "," << summary.memoryBytes << "\n";
    }
}

// In printf, %8s means "text, 8 characters wide" and %8.2f means "a number,
// 8 characters wide, with 2 digits after the dot". This lines up the columns.
void printSummaryTable(const vector<Summary>& summaries) {
    printf("\n%-8s %8s %8s %8s %10s %10s\n", "solver", "games", "mean", "median", "us/move", "mem (KB)");
    printf("---------------------------------------------------------\n");
    for (const Summary& summary : summaries) {
        printf("%-8s %8d %8.2f %8.1f %10.2f %10.1f\n", summary.solver.c_str(), summary.games,
               summary.meanShots, summary.medianShots, summary.timePerMove, summary.memoryBytes / 1024);
    }
}
