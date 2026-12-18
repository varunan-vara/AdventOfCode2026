#include <AoCUtils/AoCUtils.h>
#include <iostream>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::vector<std::vector<char>> traceGrid;

        long long partOneAnswer = 0, partTwoAnswer = 0;

        uint8_t connections(int x_index, int y_index) {
            return connections(traceGrid, x_index, y_index);
        }

        uint8_t connections(const std::vector<std::vector<char>> &inputGrid, int x_index, int y_index) {
            // top left is 0,0
            // x index goes left
            // y index goes down
            // therefore, traceGrid[y][x]

            uint8_t upMask =    (y_index > 0                        && (inputGrid[y_index - 1][x_index] == '|' || inputGrid[y_index - 1][x_index] == '7' || inputGrid[y_index - 1][x_index] == 'F' || inputGrid[y_index - 1][x_index] == '.')) ? 0b1000 : 0;
            uint8_t rightMask = (x_index < inputGrid[0].size() - 1  && (inputGrid[y_index][x_index + 1] == '-' || inputGrid[y_index][x_index + 1] == '7' || inputGrid[y_index][x_index + 1] == 'J' || inputGrid[y_index][x_index + 1] == '.')) ? 0b0100 : 0;
            uint8_t downMask =  (y_index < inputGrid.size() - 1     && (inputGrid[y_index + 1][x_index] == '|' || inputGrid[y_index + 1][x_index] == 'L' || inputGrid[y_index + 1][x_index] == 'J' || inputGrid[y_index + 1][x_index] == '.')) ? 0b0010 : 0;
            uint8_t leftMask =  (x_index > 0                        && (inputGrid[y_index][x_index - 1] == '-' || inputGrid[y_index][x_index - 1] == 'L' || inputGrid[y_index][x_index - 1] == 'F' || inputGrid[y_index][x_index - 1] == '.')) ? 0b0001 : 0;

            return upMask | rightMask | downMask | leftMask;
        }

        uint8_t priorityConnections(int x_index, int y_index) {
            // top left is 0,0
            // x index goes left
            // y index goes down
            // therefore, traceGrid[y][x]

            uint8_t upMask =    (y_index > 0                        && (traceGrid[y_index - 1][x_index] == '|' || traceGrid[y_index - 1][x_index] == '7' || traceGrid[y_index - 1][x_index] == 'F')) ? 0b1000 : 0;
            uint8_t rightMask = (x_index < traceGrid[0].size() - 1  && (traceGrid[y_index][x_index + 1] == '-' || traceGrid[y_index][x_index + 1] == '7' || traceGrid[y_index][x_index + 1] == 'J')) ? 0b0100 : 0;
            uint8_t downMask =  (y_index < traceGrid.size() - 1     && (traceGrid[y_index + 1][x_index] == '|' || traceGrid[y_index + 1][x_index] == 'L' || traceGrid[y_index + 1][x_index] == 'J')) ? 0b0010 : 0;
            uint8_t leftMask =  (x_index > 0                        && (traceGrid[y_index][x_index - 1] == '-' || traceGrid[y_index][x_index - 1] == 'L' || traceGrid[y_index][x_index - 1] == 'F')) ? 0b0001 : 0;

            return upMask | rightMask | downMask | leftMask;
        }

        char getTraceType(uint8_t connectionByte) {
            if (connectionByte == 0b0011) {
                return '7';
            }
            if (connectionByte == 0b0101) {
                return '-';
            }
            if (connectionByte == 0b0110) {
                return 'F';
            }
            if (connectionByte == 0b1001) {
                return 'J';
            }
            if (connectionByte == 0b1010) {
                return '|';
            }
            if (connectionByte == 0b1100) {
                return 'L';
            }
            return '0';
        }

        long long getPrintTime(int x_index, int y_index) {
            long long basePrintTime = (traceGrid[y_index][x_index] == '|') ? 2 : 
                            (traceGrid[y_index][x_index] == '-') ? 3 : 
                            (traceGrid[y_index][x_index] == 'F') ? 5 : 
                            (traceGrid[y_index][x_index] == '7') ? 7 : 
                            (traceGrid[y_index][x_index] == 'L') ? 11 :
                            (traceGrid[y_index][x_index] == 'J') ? 13 : 0;
            if (basePrintTime == 0) {return 0;}
            return basePrintTime * (1 + y_index + (x_index * 1000));
        }

        bool isGridSolved(const std::vector<std::vector<char>>& grid) {
            for (int i = 0; i < grid.size(); i++)  
                for (int j = 0; j < grid[i].size(); j++) 
                    if (grid[i][j] == '.') 
                        return false;
            return true;
        }

        // Grid version of priorityConnections: sides where a neighbour is already a trace pointing at (x,y)
        uint8_t forcedConnections(const std::vector<std::vector<char>> &g, int x, int y) {
            auto at = [&](int nx, int ny) -> char {
                return (ny < 0 || ny >= (int)g.size() || nx < 0 || nx >= (int)g[0].size()) ? '#' : g[ny][nx];
            };
            char u = at(x, y - 1), r = at(x + 1, y), d = at(x, y + 1), l = at(x - 1, y);
            return ((u == '|' || u == '7' || u == 'F') ? 0b1000 : 0) |
                   ((r == '-' || r == '7' || r == 'J') ? 0b0100 : 0) |
                   ((d == '|' || d == 'L' || d == 'J') ? 0b0010 : 0) |
                   ((l == '-' || l == 'L' || l == 'F') ? 0b0001 : 0);
        }

        // Part 1's deductions, started from the neighbours of (sx,sy) and spreading only as far as they change things.
        // Every tile it sets is appended to `changed` so the caller can undo it.
        // Returns false on a contradiction: a '.' with fewer than 2 possible sides, or more than 2 forced sides.
        bool propagate(std::vector<std::vector<char>> &g, int sx, int sy, std::vector<std::pair<int,int>> &changed) {
            std::vector<std::pair<int,int>> work;
            auto push4 = [&](int x, int y) {
                work.push_back({x + 1, y}); work.push_back({x - 1, y});
                work.push_back({x, y + 1}); work.push_back({x, y - 1});
            };
            push4(sx, sy);
            while (!work.empty()) {
                int x = work.back().first, y = work.back().second;
                work.pop_back();
                if (y < 0 || y >= (int)g.size() || x < 0 || x >= (int)g[0].size() || g[y][x] != '.') continue;
                uint8_t possible = connections(g, x, y), forced = forcedConnections(g, x, y);
                if (__builtin_popcount(possible) < 2 || __builtin_popcount(forced) > 2) return false;
                uint8_t shape = (__builtin_popcount(forced) == 2)   ? forced :
                                (__builtin_popcount(possible) == 2) ? possible : 0;
                if (shape == 0) continue;
                g[y][x] = getTraceType(shape);
                changed.push_back({x, y});
                push4(x, y);
            }
            return true;
        }

        int totalTiles = 0; // non-'#' tiles, counted in parse

        // Loop rule helper: length of the closed loop through (x,y) following the traces,
        // or 0 if the chain runs into a '.', a '#', or a tile that doesn't connect back.
        int closedLoopLength(const std::vector<std::vector<char>> &g, int x, int y) {
            auto shape = [](char c) -> uint8_t { return c=='7' ? 3 : c=='-' ? 5 : c=='F' ? 6 : c=='J' ? 9 : c=='|' ? 10 : c=='L' ? 12 : 0; };
            uint8_t m = shape(g[y][x]);
            if (m == 0) return 0;
            uint8_t out = m & (~m + 1); // lowest set bit: one of the tile's two exits
            int cx = x, cy = y, len = 0;
            do {
                cx += (out == 0b0100) - (out == 0b0001);
                cy += (out == 0b0010) - (out == 0b1000);
                if (cy < 0 || cy >= (int)g.size() || cx < 0 || cx >= (int)g[0].size()) return 0;
                uint8_t cm = shape(g[cy][cx]);
                uint8_t back = ((out << 2) | (out >> 2)) & 0xF;
                if (!(cm & back)) return 0;
                len++;
                out = cm & ~back & 0xF;
            } while (!(cx == x && cy == y));
            return len;
        }

        std::pair<bool, std::vector<std::vector<char>>> solveGridRecurse(
            std::vector<std::vector<char>> &testTraceGrid,
            int index_x, 
            int index_y,
            int prev_index_x,
            int prev_index_y) {
            // DEBUG: log every visit, and catch out-of-range before it indexes
            if (index_y < 0 || index_y >= (int)testTraceGrid.size() || index_x < 0 || index_x >= (int)testTraceGrid[0].size()) {
                // std::cout << "DEBUG OUT OF RANGE x=" << index_x << " y=" << index_y << " from x=" << prev_index_x << " y=" << prev_index_y << std::endl;
                return {false, testTraceGrid};
            }
            // std::cout << "DEBUG visit x=" << index_x << " y=" << index_y << " from x=" << prev_index_x << " y=" << prev_index_y
            //           << " tile=" << testTraceGrid[index_y][index_x] << std::endl;
            // Progress: one line per million visits
            static long long visitCount = 0;
            if (++visitCount % 1000000 == 0) {
                std::cout << "PROGRESS visits=" << visitCount << " at x=" << index_x << " y=" << index_y << std::endl;
            }
            // Recursive function that tests solving by following the trace
            // True condition: If all items in the grid don't have a '.'
            // 
            // 
            // Three cases: 
            // Case 1: If we reach 0,0, we are done, return the status
            if (index_x == 0 && index_y == 0) {
                return {isGridSolved(testTraceGrid), testTraceGrid};
            }

            // Cases 2-3 need a next_direction and prev direction
            uint8_t next_direction, prev_index_mask;

            // Case 2: Not at 0,0, and there is only one way to go
            uint8_t tempConnectionStore = (testTraceGrid[index_y][index_x] == '.') ? connections(testTraceGrid, index_x, index_y) :
                                          (testTraceGrid[index_y][index_x] == '7') ? 0b0011 :
                                          (testTraceGrid[index_y][index_x] == '-') ? 0b0101 :
                                          (testTraceGrid[index_y][index_x] == 'F') ? 0b0110 :
                                          (testTraceGrid[index_y][index_x] == 'J') ? 0b1001 :
                                          (testTraceGrid[index_y][index_x] == '|') ? 0b1010 :
                                                                                     0b1100;
            if (testTraceGrid[index_y][index_x] != '.' || __builtin_popcount(tempConnectionStore) == 2) {
                char tileBefore = testTraceGrid[index_y][index_x]; // for the walk back
                // Step 1: if '.', set it to the correct trace
                testTraceGrid[index_y][index_x] = (testTraceGrid[index_y][index_x] == '.') ?
                                                  getTraceType(tempConnectionStore) :
                                                  testTraceGrid[index_y][index_x];
                
                prev_index_mask = (index_x - prev_index_x == 1)  ? 0b0001 :
                                  (index_x - prev_index_x == -1) ? 0b0100 :
                                  (index_y - prev_index_y == 1)  ? 0b1000 :
                                                                   0b0010;
                
                // Arrived from a side this tile doesn't have: dead end, let the caller try something else
                if (!(tempConnectionStore & prev_index_mask)) {
                    testTraceGrid[index_y][index_x] = tileBefore; // walk back
                    return {false, testTraceGrid};
                }

                next_direction = tempConnectionStore ^ prev_index_mask;
                // std::cout << "DEBUG case2 mask=" << unsigned(tempConnectionStore) << " prev=" << unsigned(prev_index_mask)
                //           << " next=" << unsigned(next_direction) << std::endl;
                auto caseTwoResult = (next_direction == 0b0001) ?
                   solveGridRecurse(testTraceGrid, index_x - 1, index_y, index_x, index_y) :
                   (next_direction == 0b0010) ?
                   solveGridRecurse(testTraceGrid, index_x, index_y + 1, index_x, index_y) :
                   (next_direction == 0b0100) ?
                   solveGridRecurse(testTraceGrid, index_x + 1, index_y, index_x, index_y) :
                   solveGridRecurse(testTraceGrid, index_x, index_y - 1, index_x, index_y);
                if (!caseTwoResult.first) testTraceGrid[index_y][index_x] = tileBefore; // walk back
                return caseTwoResult;
            // Case 3: we need to test directions - there will be 3 possible outcomes
            } else {
                // There should be on guarunteed connection
                prev_index_mask = (index_x - prev_index_x == 1)  ? 0b0001 :
                                  (index_x - prev_index_x == -1) ? 0b0100 :
                                  (index_y - prev_index_y == 1)  ? 0b1000 :
                                                                   0b0010;
                for (uint8_t i = 0; i <= 0b1100; i++) {
                    if (__builtin_popcount(i) == 2 && (prev_index_mask & i) != 0 && (i & ~tempConnectionStore & 0xF) == 0) {
                        next_direction = i ^ prev_index_mask;
                        testTraceGrid[index_y][index_x] = (testTraceGrid[index_y][index_x] == '.') ?
                                                  getTraceType(i) :
                                                  testTraceGrid[index_y][index_x];

                        // Neighbor check: this guess must not leave an adjacent '.' with fewer than 2 possible sides
                        bool strandedNeighbor = false;
                        for (int d = 0; d < 4 && !strandedNeighbor; d++) {
                            int nx = index_x + (d == 0) - (d == 1);
                            int ny = index_y + (d == 2) - (d == 3);
                            if (ny < 0 || ny >= (int)testTraceGrid.size() || nx < 0 || nx >= (int)testTraceGrid[0].size()) continue;
                            if (testTraceGrid[ny][nx] == '.' && __builtin_popcount(connections(testTraceGrid, nx, ny)) < 2) {
                                strandedNeighbor = true;
                            }
                        }
                        if (strandedNeighbor) {
                            testTraceGrid[index_y][index_x] = '.'; // walk back, try next shape
                            continue;
                        }

                        // Propagation: spread the consequences of this guess; a contradiction anywhere rejects it
                        std::vector<std::pair<int,int>> changed;
                        if (!propagate(testTraceGrid, index_x, index_y, changed)) {
                            for (auto &c : changed) testTraceGrid[c.second][c.first] = '.'; // walk back
                            testTraceGrid[index_y][index_x] = '.';
                            continue;
                        }

                        // Loop rule: a tile propagation set must not sit on a closed loop that misses some tiles
                        bool shortLoop = false;
                        for (auto &c : changed) {
                            int loopLen = closedLoopLength(testTraceGrid, c.first, c.second);
                            if (loopLen != 0 && loopLen < totalTiles) { shortLoop = true; break; }
                        }
                        if (shortLoop) {
                            for (auto &c : changed) testTraceGrid[c.second][c.first] = '.'; // walk back
                            testTraceGrid[index_y][index_x] = '.';
                            continue;
                        }

                        std::pair<bool, std::vector<std::vector<char>>> result =
                           (next_direction == 0b0001) ?
                           solveGridRecurse(testTraceGrid, index_x - 1, index_y, index_x, index_y) :
                           (next_direction == 0b0010) ?
                           solveGridRecurse(testTraceGrid, index_x, index_y + 1, index_x, index_y) :
                           (next_direction == 0b0100) ?
                           solveGridRecurse(testTraceGrid, index_x + 1, index_y, index_x, index_y) :
                           solveGridRecurse(testTraceGrid, index_x, index_y - 1, index_x, index_y);
                        
                        if (result.first) {
                            return result;
                        } else {
                            // undo: case 3 is only reached for '.' tiles, so put it back for the next candidate
                            for (auto &c : changed) testTraceGrid[c.second][c.first] = '.'; // and everything propagation set
                            testTraceGrid[index_y][index_x] = '.';
                        }
                    }
                }
            }
            return {false, testTraceGrid};    
        }

        std::vector<std::vector<char>> solveGrid() {
            return solveGridRecurse(traceGrid, 1, 0, 0, 0).second;
        }

        // Edge-based solver. Every edge between neighbouring tiles is yes / no / unknown (1 / 0 / -1).
        // Two rules run until nothing changes:
        //   degree: every non-'#' tile has exactly 2 yes edges
        //   loop:   an unknown edge joining two tiles already connected would close a loop, so it is 'no'
        //           unless that loop would cover every tile
        // On success the shapes are written into `grid` and true is returned.
        // shortcut: no guessing, so it returns false if the rules alone leave edges undecided; add branching (copy + retry) if that happens.
        bool solveByEdges(std::vector<std::vector<char>> &grid) {
            const int H = grid.size(), W = grid[0].size();
            std::vector<int8_t> hEdge(H * W, -1), vEdge(H * W, -1); // hEdge: (x,y)-(x+1,y), vEdge: (x,y)-(x,y+1)
            const uint8_t dirs[4] = {0b1000, 0b0100, 0b0010, 0b0001}; // up, right, down, left

            auto edge = [&](int x, int y, uint8_t dir) -> int8_t* {
                switch (dir) {
                    case 0b1000: return y > 0     ? &vEdge[(y - 1) * W + x] : nullptr;
                    case 0b0100: return x < W - 1 ? &hEdge[y * W + x]       : nullptr;
                    case 0b0010: return y < H - 1 ? &vEdge[y * W + x]       : nullptr;
                    default:     return x > 0     ? &hEdge[y * W + x - 1]   : nullptr;
                }
            };
            auto setEdge = [](int8_t *e, int8_t v) { if (*e != -1 && *e != v) return false; *e = v; return true; };
            auto shape = [](char c) -> uint8_t { return c=='7' ? 3 : c=='-' ? 5 : c=='F' ? 6 : c=='J' ? 9 : c=='|' ? 10 : c=='L' ? 12 : 0; };

            // Start from what is already known: '#' has no edges, a trace has exactly its own two
            int total = 0;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    char c = grid[y][x];
                    if (c != '#') total++;
                    uint8_t m = shape(c);
                    for (uint8_t dir : dirs) {
                        int8_t *e = edge(x, y, dir);
                        if (!e) { if (m & dir) return false; continue; }
                        if (c == '#' && !setEdge(e, 0)) return false;
                        if (m && !setEdge(e, (m & dir) ? 1 : 0)) return false;
                    }
                }
            }

            std::vector<int> parent(H * W), size(H * W);
            auto find = [&](int a) { while (parent[a] != a) { parent[a] = parent[parent[a]]; a = parent[a]; } return a; };

            bool changed = true;
            while (changed) {
                changed = false;

                // Degree rule
                for (int y = 0; y < H; y++) {
                    for (int x = 0; x < W; x++) {
                        if (grid[y][x] == '#') continue;
                        int yes = 0;
                        std::vector<int8_t*> unknown;
                        for (uint8_t dir : dirs) {
                            int8_t *e = edge(x, y, dir);
                            if (!e) continue;
                            if (*e == 1) yes++;
                            else if (*e == -1) unknown.push_back(e);
                        }
                        if (yes > 2 || yes + (int)unknown.size() < 2) return false;
                        if (!unknown.empty() && (yes == 2 || yes + (int)unknown.size() == 2)) {
                            for (int8_t *e : unknown) *e = (yes == 2) ? 0 : 1;
                            changed = true;
                        }
                    }
                }

                // Loop rule: join tiles along yes edges, then forbid unknown edges that would close a short loop
                for (int i = 0; i < H * W; i++) { parent[i] = i; size[i] = 1; }
                for (int pass = 0; pass < 2; pass++) {
                    for (int y = 0; y < H; y++) {
                        for (int x = 0; x < W; x++) {
                            for (uint8_t dir : {dirs[1], dirs[2]}) { // right and down cover every edge once
                                int8_t *e = edge(x, y, dir);
                                if (!e) continue;
                                int a = find(y * W + x), b = find(dir == dirs[1] ? y * W + x + 1 : (y + 1) * W + x);
                                if (pass == 0 && *e == 1) {
                                    if (a == b) { if (size[a] != total) return false; continue; } // closed loop that misses tiles
                                    if (size[a] < size[b]) std::swap(a, b);
                                    parent[b] = a; size[a] += size[b];
                                } else if (pass == 1 && *e == -1 && a == b && size[a] != total) {
                                    *e = 0; changed = true;
                                }
                            }
                        }
                    }
                }
            }

            // Everything must be decided: every non-'#' tile has exactly 2 yes edges
            std::vector<std::vector<char>> solved = grid;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (grid[y][x] == '#') continue;
                    uint8_t mask = 0;
                    for (uint8_t dir : dirs) { int8_t *e = edge(x, y, dir); if (e && *e == 1) mask |= dir; }
                    if (__builtin_popcount(mask) != 2) return false;
                    solved[y][x] = getTraceType(mask);
                }
            }
            grid = solved;
            return true;
        }

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            traceGrid = challengeInput.get2DArray();
            ////////////////////////////////////////////////
            //                                            //
            //                   Part 1                   //
            //                                            //
            ////////////////////////////////////////////////
            uint8_t tempForcedConnectionsStore;
            char tempTraceStore;
            bool change = true;
            while (change == true) {
                change = false;
                for (int y = 0; y < traceGrid.size(); y++) {
                    for (int x = 0; x < traceGrid[y].size(); x++) {
                        // Step 1: Check 'forced connections'
                        tempTraceStore = traceGrid[y][x];
                        tempForcedConnectionsStore = priorityConnections(x,y);
                        // Check for broken connections that have only two connections available
                        if (tempTraceStore == '.' && __builtin_popcount(tempForcedConnectionsStore) == 2) {
                            change = true;
                            traceGrid[y][x] = getTraceType(tempForcedConnectionsStore);
                        }

                        // Step 2: Check 'maybe' connections (aka '.' cells count)
                        tempTraceStore = traceGrid[y][x];
                        tempForcedConnectionsStore = connections(x,y);
                        // Check for broken connections that have only two connections available
                        if (tempTraceStore == '.' && __builtin_popcount(tempForcedConnectionsStore) == 2) {
                            change = true;
                            traceGrid[y][x] = getTraceType(tempForcedConnectionsStore);
                        }
                    }
                }
            }
            for (int j = 0; j < traceGrid.size(); j++) {
                for (int i = 0; i < traceGrid[j].size(); i++) {
                    partOneAnswer += getPrintTime(i,j);
                }
            }

            ////////////////////////////////////////////////
            //                                            //
            //                   Part 2                   //
            //                                            //
            ////////////////////////////////////////////////

            // Strategy - start at index 0,0 - walk through each tile until the 
            // current index is 0,0 again. Then check it any . tiles are left, 
            // something is wrong. 
            //
            // Keep track of assumption tiles - walk back and change the last assumption

            // 0,0 is filled; start at 1,0 having come from 0,0
            for (auto &row : traceGrid)
                for (char c : row)
                    if (c != '#') totalTiles++;
            if (solveByEdges(traceGrid)) { // writes the solved shapes into the member grid, which getPrintTime reads

                // TEST: walk the loop from 0,0 and check it visits every non-'#' tile exactly once
                {
                    auto shape = [](char c) -> uint8_t { return c=='7' ? 3 : c=='-' ? 5 : c=='F' ? 6 : c=='J' ? 9 : c=='|' ? 10 : c=='L' ? 12 : 0; };
                    int total = 0, steps = 0, wx = 0, wy = 0;
                    uint8_t came = 0;
                    for (auto &row : traceGrid) for (char c : row) if (c != '#') total++;
                    do {
                        uint8_t out = (steps == 0) ? (shape(traceGrid[wy][wx]) & 0b0100) : (shape(traceGrid[wy][wx]) & ~came & 0xF);
                        if (out == 0) break;
                        wx += (out == 0b0100) - (out == 0b0001);
                        wy += (out == 0b0010) - (out == 0b1000);
                        came = ((out << 2) | (out >> 2)) & 0xF;
                        steps++;
                    } while (!(wx == 0 && wy == 0) && steps <= total);
                    std::cout << "TEST loop tiles=" << steps << " expected=" << total << (steps == total ? " PASS" : " FAIL") << std::endl;
                }
                for (int j = 0; j < traceGrid.size(); j++) {
                    for (int i = 0; i < traceGrid[j].size(); i++) {
                        partTwoAnswer += getPrintTime(i,j);
                    }
                }
            }
        }

        std::string part1() override {
            return std::to_string(partOneAnswer);
        }

        std::string part2() override {
            // Based on how part 1 and 2 run, part 1 already made the obvious fixes - proceed to guessing and checking...
            return std::to_string(partTwoAnswer);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
