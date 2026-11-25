#include "Benchmark.h"
#include "BoardGenerator.h"
#include <chrono>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>

using namespace std;

Benchmark::Benchmark(int n, unsigned int baseSeed) {
    this->n = n;
    this->baseSeed = baseSeed;
}

GameRecord Benchmark::playOneGame(Solver* s, int gameIndex) {
    Board board = makeBoardForGame(n, baseSeed, gameIndex);

    GameRecord rec;
    rec.solver = s->name();
    rec.game = gameIndex;
    rec.seed = baseSeed + gameIndex;
    rec.n = n;
    rec.valid = true;

    // solver gets a different seed than the board (otherwise the random
    // solver's shuffle would be correlated with the board generator lol)
    s->reset(n, STANDARD_FLEET, (baseSeed + gameIndex) * 7919u + 13u);

    double total = 0, worst = 0;
    int moves = 0;
    int maxMoves = n * n;   // a correct solver can never need more than this

    while (!board.allSunk() && moves < maxMoves) {
        auto t0 = chrono::steady_clock::now();
        int cell = s->nextShot();
        auto t1 = chrono::steady_clock::now();

        ShotResult res = board.fire(cell);   // not timed, this is the referee

        auto t2 = chrono::steady_clock::now();
        s->feedback(cell, res);
        auto t3 = chrono::steady_clock::now();

        double us = chrono::duration<double, micro>(t1 - t0).count()
                  + chrono::duration<double, micro>(t3 - t2).count();
        total += us;
        worst = max(worst, us);
        moves++;
        if (res.alreadyShot) rec.valid = false;   // solver repeated a cell = bug
    }
    if (!board.allSunk()) rec.valid = false;

    rec.shots = board.getShotsFired();
    rec.totalUs = total;
    rec.avgUsPerMove = moves > 0 ? total / moves : 0;
    rec.maxUsMove = worst;
    rec.memBytes = s->memoryBytes();
    return rec;
}

Summary Benchmark::runSolver(const string& key, int games, ofstream* csv, bool progress) {
    Solver* s = makeSolver(key);
    if (!s) {
        cout << "unknown solver: " << key << endl;
        return Summary();
    }
    vector<GameRecord> recs;
    recs.reserve(games);
    auto start = chrono::steady_clock::now();

    for (int g = 0; g < games; g++) {
        GameRecord r = playOneGame(s, g);
        recs.push_back(r);
        if (csv) writeCsvRow(*csv, r);

        // progress bar every 2%
        if (progress && (g % max(1, games / 50) == 0 || g == games - 1)) {
            int pct = (int)(100.0 * (g + 1) / games);
            double secs = chrono::duration<double>(chrono::steady_clock::now() - start).count();
            printf("\r  %-7s [%-25s] %3d%%  (%d/%d games, %.1fs)", key.c_str(),
                   string(pct / 4, '#').c_str(), pct, g + 1, games, secs);
            fflush(stdout);
        }
    }
    if (progress) printf("\n");
    delete s;
    return summarize(key, recs);
}

Summary Benchmark::summarize(const string& solver, const vector<GameRecord>& recs) {
    Summary sm;
    sm.solver = solver;
    sm.games = recs.size();
    if (recs.empty()) return sm;

    vector<int> shots;
    double sum = 0, usSum = 0, memSum = 0;
    for (auto& r : recs) {
        shots.push_back(r.shots);
        sum += r.shots;
        usSum += r.avgUsPerMove;
        memSum += r.memBytes;
        if (!r.valid) sm.invalidGames++;
    }
    sort(shots.begin(), shots.end());
    sm.mean = sum / recs.size();
    int m = shots.size();
    sm.median = (m % 2 == 1) ? shots[m / 2] : (shots[m / 2 - 1] + shots[m / 2]) / 2.0;
    sm.minShots = shots.front();
    sm.maxShots = shots.back();
    double var = 0;
    for (int x : shots) var += (x - sm.mean) * (x - sm.mean);
    sm.stddev = sqrt(var / m);
    sm.avgUsPerMove = usSum / recs.size();
    sm.avgMemBytes = memSum / recs.size();
    return sm;
}

void Benchmark::writeCsvHeader(ofstream& out) {
    out << "solver,game,seed,n,shots,total_us,avg_us_per_move,max_us_move,mem_bytes,valid\n";
}

void Benchmark::writeCsvRow(ofstream& out, const GameRecord& r) {
    out << r.solver << "," << r.game << "," << r.seed << "," << r.n << "," << r.shots << ","
        << r.totalUs << "," << r.avgUsPerMove << "," << r.maxUsMove << "," << r.memBytes << ","
        << (r.valid ? 1 : 0) << "\n";
}

void Benchmark::printSummaryTable(const vector<Summary>& sums) {
    printf("\n%-8s %7s %7s %7s %7s %5s %5s %12s %11s\n",
           "solver", "games", "mean", "median", "stddev", "min", "max", "us/move", "mem(KB)");
    printf("-------------------------------------------------------------------------------\n");
    for (auto& s : sums) {
        printf("%-8s %7d %7.2f %7.1f %7.2f %5d %5d %12.2f %11.1f", s.solver.c_str(), s.games, s.mean,
               s.median, s.stddev, s.minShots, s.maxShots, s.avgUsPerMove, s.avgMemBytes / 1024.0);
        if (s.invalidGames > 0) printf("   <-- %d INVALID GAMES", s.invalidGames);
        printf("\n");
    }
}

void Benchmark::writeSummaryCsv(const string& path, const vector<Summary>& sums) {
    ofstream out(path);
    out << "solver,games,mean,median,stddev,min,max,avg_us_per_move,avg_mem_bytes,invalid_games\n";
    for (auto& s : sums) {
        out << s.solver << "," << s.games << "," << s.mean << "," << s.median << "," << s.stddev << ","
            << s.minShots << "," << s.maxShots << "," << s.avgUsPerMove << "," << s.avgMemBytes << ","
            << s.invalidGames << "\n";
    }
}
