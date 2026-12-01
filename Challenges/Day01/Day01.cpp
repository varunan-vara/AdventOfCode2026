#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>

class Solution : public AoCUtils::Solution {
    std::vector<std::pair<int,int>> counts;

    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {

            AoCUtils::InputFile &challengeInput = challenge.input;
            int n = challengeInput.numberOfLines();

            std::map<int, int> counts_map;

            for (int i = 0; i < n; i++) {
                counts_map[std::stoi(challengeInput.getLine(i))] ++;
            }

            counts = std::vector<std::pair<int, int>> (counts_map.begin(), counts_map.end());
            std::sort(
                counts.begin(), counts.end(), [](const auto& a, const auto& b){return a.second > b.second;}
            );

        }

        std::string part1() override {

            return std::to_string(counts[0].first * counts[1].first * counts[2].first);
        }

        std::string part2() override {
            int n = counts.size();

            return std::to_string(counts[n - 1].first * counts[n - 2].first * counts[n - 3].first);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
