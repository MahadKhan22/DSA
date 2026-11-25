#ifndef SOLVER_H
#define SOLVER_H

#include <string>
#include <vector>
#include <random>
#include "Common.h"

// ---------------------------------------------------------------
// Solver = abstract base class for every tier.
// the harness (Benchmark.cpp) and the gui only ever talk to a Solver*,
// so adding a new algorithm = make a subclass + add it to makeSolver().
//
// game loop (in Benchmark::playOneGame and the gui):
//     cell = solver->nextShot();
//     res  = board.fire(cell);
//     solver->feedback(cell, res);
// ---------------------------------------------------------------
class Solver {
public:
    virtual ~Solver() {}

    // short id used in the csv + command line, e.g. "tier2"
    virtual std::string name() const = 0;

    // start a new game. MUST be called before the first nextShot().
    // subclasses should call Solver::reset() first to set up the shared stuff
    virtual void reset(int n, const std::vector<int>& fleet, unsigned int seed);

    // which cell do we shoot next
    virtual int nextShot() = 0;

    // tell the solver what happened. base version updates the knowledge grid
    // (state) and the list of remaining ships, subclasses call it then do their own thing
    virtual void feedback(int cell, const ShotResult& res);

    // rough estimate of how much memory the solver's data structures use
    // (proposal wanted us to compare space too). not exact, just sizes of the big containers
    // used in: Benchmark.cpp (csv column mem_bytes)
    virtual size_t memoryBytes() const { return 0; }

    // for the gui heatmap toggle. returns false if this solver doesnt have one
    virtual bool getHeatmap(std::vector<double>& out) const { (void)out; return false; }

    // one line of text the gui shows, like "mode: TARGET"
    virtual std::string debugInfo() const { return ""; }

protected:
    int n = 10;
    std::vector<int> state;        // CellState for every cell (what we know)
    std::vector<int> remaining;    // lengths of ships not sunk yet
    std::mt19937 rng;

    int smallestRemaining() const;
    int largestRemaining() const;
    int countRemaining(int len) const;   // how many unsunk ships have this length
    bool inside(int r, int c) const { return r >= 0 && r < n && c >= 0 && c < n; }
};

// factory, used by main.cpp, Benchmark.cpp, gui_main.cpp and the tests
// keys: "random", "hunt", "tier1", "tier2", "tier3", "tier4"
Solver* makeSolver(const std::string& key);
std::vector<std::string> allSolverKeys();
std::string prettySolverName(const std::string& key);   // for the gui buttons

#endif
