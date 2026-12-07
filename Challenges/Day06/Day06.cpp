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


class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::vector<std::vector<int>> unweightedGraph;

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
        }

        std::string part1() override {
            // Find the node in the middle of the graph
            std::vector<std::vector<std::pair<int,int>>> nextNodes;
            std::vector<std::unordered_map<int, int>> assessedNodes;

            for (int i = 0; i < unweightedGraph.size(); i++)
                if (unweightedGraph[i].size() == 2)
                    nextNodes.push_back({{i,0}});
            assessedNodes.resize(4);
            for (int n = 0; n < nextNodes.size(); n++)
                assessedNodes[n][nextNodes[n][0].first] = 0;

            for (int d = 0; d < unweightedGraph.size(); d++) {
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
            return "Not done";
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
