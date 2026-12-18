#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <queue>
#include <map>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::vector<std::vector<std::string>> regions;

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            regions.push_back(std::vector<std::string>());
            for (int i = 0, j = 0; i < challengeInput.numberOfLines(); i++) {
                std::string line = challengeInput.getLine(i);
                if (line.size() <= 1) {
                    regions.push_back(std::vector<std::string>());
                    j++;
                } else {
                    regions[j].push_back(line);
                }
            }
        }

        int instructionsToResolveRobotPartOne(int x, int y, int r) {
            std::queue<std::vector<int>> coordsToTest;
            std::map<std::pair<int, int>, bool> visited;
            coordsToTest.push({x,y,0});
            while (coordsToTest.size() > 0) {
                if (coordsToTest.front()[1] < 0 || coordsToTest.front()[1] >= regions[r].size() ||
                    coordsToTest.front()[0] < 0 || coordsToTest.front()[0] >= regions[r][coordsToTest.front()[1]].size()) {
                    coordsToTest.pop();
                    continue;
                }
                std::pair<int, int> current = {coordsToTest.front()[0], coordsToTest.front()[1]};
                if (visited.count(current)) {
                    coordsToTest.pop();
                    continue;
                }
                visited[current] = true;
                if (regions[r][coordsToTest.front()[1]][coordsToTest.front()[0]] == '@') {
                    return coordsToTest.front()[2];
                }
                if (regions[r][coordsToTest.front()[1]][coordsToTest.front()[0]] == '.' || 
                    regions[r][coordsToTest.front()[1]][coordsToTest.front()[0]] == 'S') {
                    coordsToTest.push({coordsToTest.front()[0] + 1, coordsToTest.front()[1], coordsToTest.front()[2] + 1});
                    coordsToTest.push({coordsToTest.front()[0] - 1, coordsToTest.front()[1], coordsToTest.front()[2] + 1});
                    coordsToTest.push({coordsToTest.front()[0], coordsToTest.front()[1] + 1, coordsToTest.front()[2] + 1});
                    coordsToTest.push({coordsToTest.front()[0], coordsToTest.front()[1] - 1, coordsToTest.front()[2] + 1});
                }
                coordsToTest.pop();
            }
            return -1;
        }

        std::string part1() override {
            // From the description, each robot has its own maze area
            std::vector<long long> instructionCounts;
            long long finalAnswer = 1;
            for (int r = 0; r < regions.size(); r++) {
                int totalInstructions = 0;
                for (int i = 0; i < regions[r].size(); i++) {
                    for (int j = 0; j < regions[r][i].size(); j++) {
                        if (regions[r][i][j] == 'S') {
                            totalInstructions += instructionsToResolveRobotPartOne(j, i, r);
                        }
                    }
                }
                instructionCounts.push_back(totalInstructions);
                finalAnswer *= totalInstructions;
            }
            std::string returnString = "( " + std::to_string(instructionCounts[0]) + " ";
            for (int a = 1; a < instructionCounts.size(); a++) {
                returnString += "* " + std::to_string(instructionCounts[a]) + " ";
            }
            return returnString + ") --> " + std::to_string(finalAnswer);
        }

        std::string part2() override {
            return "Part 2 not implemented";
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
