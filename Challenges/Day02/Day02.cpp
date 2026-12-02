#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <map>
#include <string>
#include <vector>

class Solution : public AoCUtils::Solution {
    std::string waypointList;
    std::map<char,int> waypointOrder = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            waypointList = challengeInput.getLine(0);
        }

        std::string part1() override {

            int n = waypointList.length();
            int lengthTraveled = 0;
            char currentWaypoint = 'r';

            for (int i = 0; i < n; i++) {
                int difference = (waypointOrder[waypointList[i]] - waypointOrder[currentWaypoint]) % 6;
                lengthTraveled += (difference <= 0) ? difference + 6 : difference;
                currentWaypoint = waypointList[i];
            }

            return std::to_string(lengthTraveled);
        }

        std::string part2() override {
            std::vector<char> waypointArray (waypointList.begin(), waypointList.end());

            std::sort(waypointArray.begin(), waypointArray.end(), [this](const auto& a, const auto& b) {
                return (waypointOrder[a] == 0 ? 6 : waypointOrder[a]) > (waypointOrder[b] == 0 ? 6 : waypointOrder[b]);
            });

            int i = 0;
            int lengthTraveled = 0;
            int modifier = 0;

            for (auto waypoint : std::vector<char>{'r', 'v', 'b', 'g', 'y', 'o'}) {
                if (waypointArray[i] == waypoint)
                    lengthTraveled -= modifier, modifier = 0;
                while (waypointArray[i] == waypoint) {
                    lengthTraveled += 6;
                    i++;
                }
                modifier += 1;
            }

            return std::to_string(lengthTraveled);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
