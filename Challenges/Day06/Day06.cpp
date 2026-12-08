#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
#include <map>

#define ID1_X 47
#define ID1_Y 30
#define ID2_X 29
#define ID2_Y 59
#define ID3_X 56
#define ID3_Y 35

#define PART_TWO_ID 2026


class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::vector<std::vector<int>> unweightedGraph;
        std::vector<int> cornerNodeIndices;
        int lightCount = 0, sideLength = 0;

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            std::vector<std::string> challengeInputStrings = challengeInput.getParsedInput();
            int maxId = 0;
            for (auto &s : challengeInputStrings) maxId = std::max(maxId, std::stoi(s));
            unweightedGraph = std::vector<std::vector<int>>(maxId + 1);

            for (int i = 0; i < challengeInputStrings.size(); i++) {
                int graphIndex = std::stoi(challengeInputStrings[i]);
                std::vector<std::string> connectionNodes = AoCUtils::InputFile::getDelimited2DArray(challengeInputStrings[i].substr(challengeInputStrings[i].find('-') + 1), ',');
                for (auto cn : connectionNodes) {
                    unweightedGraph[graphIndex].push_back(std::stoi(cn));
                    unweightedGraph[std::stoi(cn)].push_back(graphIndex);
                }
            }

            for (int i = 0; i < unweightedGraph.size(); i++) {
                if (unweightedGraph[i].size() == 2)
                    cornerNodeIndices.push_back(i);
                if (!unweightedGraph[i].empty())
                    lightCount++;
            }

            sideLength = std::lround(std::sqrt(lightCount));
        }

        std::string part1() override {
            // Find the node in the middle of the graph using BFS
            // Outer vectors are of size 4, running 4 parallel BFS algs
            // Inner vectors are part of the actual BFS alg
            std::vector<std::vector<std::pair<int,int>>> nextNodes;
            std::vector<std::unordered_map<int, int>> assessedNodes;

            // Initalize 4 next vectors for each BFS
            for (int i = 0; i < cornerNodeIndices.size(); i++)
                nextNodes.push_back({{cornerNodeIndices[i],0}});
            assessedNodes.resize(4);
            for (int n = 0; n < nextNodes.size(); n++)
                assessedNodes[n][nextNodes[n][0].first] = 0;

            // Run each BFS
            for (int d = 0; d < unweightedGraph.size(); d++) {
                // Iterate over each BFS - each additional round of newly discovered nodes is another layer 
                // layer towards the middle diagonally
                for (int n = 0; n < nextNodes.size(); n++) {
                    while (!nextNodes[n].empty() && nextNodes[n][0].second == d) {
                        int nodeNumber = nextNodes[n][0].first;

                        for (int neighbour : unweightedGraph[nodeNumber]) {
                            if (assessedNodes[n].find(neighbour) == assessedNodes[n].end()) {
                                assessedNodes[n][neighbour] = d + 1; // mark on enqueue so it isn't queued twice
                                nextNodes[n].push_back({neighbour, d + 1});
                            }
                        }

                        nextNodes[n].erase(nextNodes[n].begin());
                    }
                }
                // The middle will be reached by all nodes at the same time
                for (auto &entry : nextNodes[0]) {
                    bool allEqual = true;
                    for (int n = 1; n < nextNodes.size() && allEqual; n++) {
                        auto it = assessedNodes[n].find(entry.first);
                        allEqual = it != assessedNodes[n].end() && it->second == d + 1;
                    }
                    if (allEqual) return std::to_string(entry.first);
                }
            }

            return "";
        }

        std::string part2() override {
            // Strategy: Use the IDs to line up the corners in cardinal directinos (NW NE SW SE)
            // Then, work inwords across each value in a spiral until reaching the desired id
            // Use x increases right, y increases down
            // 
            // Cannot find unique spot in grid that is (x,y,z) distance from the three given points - since
            // we are not using radii (we don't know if traversing a direction in the graph is going in a
            // consistent direction, meaning we don't know if we are going diagonally or straight), we have
            // to use a diamond perimeter (ie how many coordinates across do we traverse up/down/left/right).
            // With three diamonds, there are potentially several intersections.
            // 
            //  - NWC = (0,0)
            //  - NEC = (a,0)
            //  - SWC = (0,a)
            //  - SEC = (a,a)
            // 
            // where a = this.sideLength
            int NWC = 0, NEC = 0, SWC = 0, SEC = 0;

            // Another note - NWC is not (0,0) -- oops
            // Remember NWC's x0 and y0

            int x0, y0, x0plusy0, x0minusy0;

            // lengthsFromCorners[i] describes distances from the 3 known nodes at node i
            // lengthsFromCorners[i][j] describes the distance from node j to node i for j represents [0 (NULL), 1, 2, 3]
            std::vector<std::vector<int>> lengthsFromAnchors(unweightedGraph.size(), std::vector<int>(4, -1));
            std::vector<std::vector<std::pair<int,int>>> nextNodes;

            // Initalize 4 next vectors for each BFS (note index 0 is a dummy)
            for (int i = 0; i <= 3; i++)
                nextNodes.push_back({{i,0}});
            
            lengthsFromAnchors[1][1] = 0, lengthsFromAnchors[2][2] = 0, lengthsFromAnchors[3][3] = 0;

            // Limit
            for (int d = 0; d < unweightedGraph.size(); d++) {
                // Run 3 BFS searches from the known ids
                for (int n = 1; n <= 3; n++) {
                    while (!nextNodes[n].empty() && nextNodes[n][0].second == d) {
                        int nodeNumber = nextNodes[n][0].first;

                        for (int neighbour : unweightedGraph[nodeNumber]) {
                            if (lengthsFromAnchors[neighbour][n] == -1) {
                                lengthsFromAnchors[neighbour][n] = d + 1; // mark on enqueue so it isn't queued twice
                                nextNodes[n].push_back({neighbour, d + 1});
                            }
                        }

                        nextNodes[n].erase(nextNodes[n].begin());
                    }
                }
                // Check if a corner has been found
                for (int cornerIndex = 0; cornerIndex < cornerNodeIndices.size(); cornerIndex++) {
                    int corner = cornerNodeIndices[cornerIndex];
                    int d1 = lengthsFromAnchors[corner][1], d2 = lengthsFromAnchors[corner][2], d3 = lengthsFromAnchors[corner][3];
                    if (d1 != -1 && d2 != -1 && d3 != -1) {
                        if (d1 - d2 == (ID1_X + ID1_Y) - (ID2_X + ID2_Y)
                            && d1 - d3 == (ID1_X + ID1_Y) - (ID3_X + ID3_Y)) {
                                NWC = corner;
                                x0plusy0 = ID1_X + ID1_Y - d1;
                            }
                        if (d1 - d2 == (ID1_Y - ID1_X) - (ID2_Y - ID2_X)
                            && d1 - d3 == (ID1_Y - ID1_X) - (ID3_Y - ID3_X)) {
                                NEC = corner;
                                x0minusy0 = d1 + ID1_X - ID1_Y - (sideLength - 1);
                            }
                        if (d1 - d2 == (ID1_X - ID1_Y) - (ID2_X - ID2_Y)
                            && d1 - d3 == (ID1_X - ID1_Y) - (ID3_X - ID3_Y)) {
                                SWC = corner;
                            }
                        if (d1 - d2 == (ID2_X + ID2_Y) - (ID1_X + ID1_Y)
                            && d1 - d3 == (ID3_X + ID3_Y) - (ID1_X + ID1_Y)) {
                                SEC = corner;
                            }
                    }
                }
                if (NWC != 0 && NEC != 0 && SWC != 0 && SEC != 0) {
                    break;
                }
            }

            x0 = (x0plusy0 + x0minusy0) / 2;
            y0 = (x0plusy0 - x0minusy0) / 2;
            
            // Now, find the id that is being searched for
            // using BFS yet again
            std::vector<std::vector<std::pair<int,int>>> cornerNextNodes = {{{NWC, 0}}, {{NEC, 0}}, {{SWC, 0}}, {{SEC, 0}}};
            std::vector<std::unordered_map<int, int>> assessedNodes(4);
            int x,y;
            for (int n = 0; n < cornerNextNodes.size(); n++)
                assessedNodes[n][cornerNextNodes[n][0].first] = 0;

            // Limit
            for (int d = 0; d < unweightedGraph.size(); d++) {
                // BFS from 4 corners
                for (int n = 0; n < cornerNextNodes.size(); n++) {
                    while (!cornerNextNodes[n].empty() && cornerNextNodes[n][0].second == d) {
                        int nodeNumber = cornerNextNodes[n][0].first;

                        for (int neighbour : unweightedGraph[nodeNumber]) {
                            if (assessedNodes[n].find(neighbour) == assessedNodes[n].end()) {
                                assessedNodes[n][neighbour] = d + 1; // mark on enqueue so it isn't queued twice
                                cornerNextNodes[n].push_back({neighbour, d + 1});
                            }
                        }

                        cornerNextNodes[n].erase(cornerNextNodes[n].begin());
                    }
                }
                // Calculate coordinates against NW and NE, then check against SW and SE (not needed though)
                // Distances from NW, NE, SW, SE. Outside the loop because d is the loop counter there
                if (assessedNodes[0].count(PART_TWO_ID) != 0 && assessedNodes[1].count(PART_TWO_ID) != 0 && assessedNodes[2].count(PART_TWO_ID) != 0 && assessedNodes[3].count(PART_TWO_ID) != 0) {
                    int a = assessedNodes[0].at(PART_TWO_ID);
                    int b = assessedNodes[1].at(PART_TWO_ID);
                    int c = assessedNodes[2].at(PART_TWO_ID);
                    int e = assessedNodes[3].at(PART_TWO_ID);

                    int x_temp = x0 + ((a - b + (sideLength - 1)) / 2);
                    int y_temp = y0 + ((a + b - (sideLength - 1)) / 2);

                    if (a + e == 2 * (sideLength - 1) && b + c == 2 * (sideLength - 1)) {
                        x = x_temp, y = y_temp;
                        break;
                    }
                }
            }


            return std::to_string(x) + "," + std::to_string(y);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
