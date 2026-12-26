#ifndef SOLVER_H
#define SOLVER_H

#include <random>
#include <string>
#include <vector>
#include "Common.h"

// =====================================================================
// Solver = the parent class of every algorithm.
//
// A game always goes like this:
//     solver->reset(seed);                    start a new game
//     repeat until all ships are sunk:
//         cell = solver->nextShot();          solver picks a cell
//         result = board.fire(cell);          board says hit, miss or sunk
//         solver->feedback(cell, result);     solver remembers the result
//
// "virtual" means a child class can have its own version of the function.
// "= 0" means a child class MUST have its own version.
// =====================================================================
class Solver {
public:
    virtual ~Solver() {}

    // Short name, like "tier2". Used on the command line and in the csv files.
    virtual std::string name() const = 0;

    virtual void reset(unsigned int seed);
    virtual int nextShot() = 0;
    virtual void feedback(int cell, const ShotResult& result);

    // Roughly how many bytes the solver's lists are using.
    virtual size_t memoryBytes() const = 0;

    // One number per cell for the GUI heatmap. An empty list means "no heatmap".
    virtual std::vector<double> getHeatmap() const;

    // A short line about what the solver is doing right now. Shown in the GUI.
    virtual std::string statusText() const = 0;

protected:
    std::vector<CellState> cellState;   // what we know about every cell
    std::vector<int> shipsLeft;         // lengths of the ships that are not sunk yet
    std::mt19937 randomGenerator;

    int smallestShipLeft() const;
    int countShipsLeft(int length) const;   // how many unsunk ships have this length
};

// Creates a solver from its short name. Returns nullptr if the name is unknown.
// The caller has to delete the solver when it is done with it.
Solver* makeSolver(const std::string& key);

// The short names of all solvers, in the order we show them.
std::vector<std::string> allSolverKeys();

// The longer name that the GUI shows.
std::string prettySolverName(const std::string& key);

#endif
