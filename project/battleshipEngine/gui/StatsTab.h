#ifndef STATS_TAB_H
#define STATS_TAB_H

// =====================================================================
// StatsTab = the "Statistics" tab. Runs a small benchmark of every solver
// and shows a table and a bar chart of the results.
// =====================================================================

// Call once per frame: plays a few more games if the benchmark is running.
void updateStatsTab();

// Call once per frame while the tab is open: draws everything.
void drawStatsTab();

#endif
