#include <AoCUtils/AoCUtils.h>
#include <iostream>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        // void parse() override {
        //     AoCUtils::InputFile &challengeInput = challenge.input;
        // }

        std::string part1() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            std::vector<std::vector<char>> treeMap = challengeInput.get2DArray();

            int numSquares = 0;

            // i is down, j is right

            for (int i = 0; i < treeMap.size() - 1; i++) {
                for (int j = 0; j < treeMap[i].size() - 1; j++) {
                    if (treeMap[i][j] == '.')
                        continue;
                    
                    for (int k = 1; i + k < treeMap.size() && j + k < treeMap.size(); k++)
                        if (treeMap[i + k][j] == '#' && treeMap[i][j + k] == '#' && treeMap[i + k][j + k] == '#') 
                            numSquares++;
                }
            }

            return std::to_string(numSquares);
        }

        std::string part2() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            std::vector<std::vector<char>> treeMap = challengeInput.get2DArray();

            int numSquares = 0;

            // i is down, j is right

            for (int i = 0; i < treeMap.size() - 1; i++) {
                for (int j = 0; j < treeMap[i].size(); j++) {
                    if (treeMap[i][j] == '.')
                        continue;
                    
                    for (int k = 1; i + k < treeMap.size(); k++) {
                        for (int l = 0; j + l < treeMap[i].size(); l++) {
                            int p2_x = i + k, 
                                p2_y = j + l, 
                                p3_x = i + k + l, 
                                p3_y = j + l - k, 
                                p4_x = i + l, 
                                p4_y = j - k;
                            
                            if (p3_x < treeMap.size() && 
                                p3_y >= 0 && p4_x < treeMap.size() && 
                                p4_y >= 0 &&
                                treeMap[p2_x][p2_y] == '#' && 
                                treeMap[p3_x][p3_y] == '#' &&
                                treeMap[p4_x][p4_y] == '#') 
                                numSquares ++;
                            
                        }
                    }
                }
            }

            return std::to_string(numSquares);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
