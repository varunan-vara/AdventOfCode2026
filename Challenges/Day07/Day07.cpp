#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <map>
#include <vector>
#include <set>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::map<std::string, std::pair<int,int>> locations;

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            std::vector<std::vector<std::string>> locationInstructions = challengeInput.getDelimited2DArray(' ');

            // Create a DAG of dependent instructions
            std::vector<int> instructionOrder;
            std::set<std::string> assessedInstructions;
            // First, remove the specific location instructions
            for (int i = 0; i < locationInstructions.size(); i++) {
                if (locationInstructions[i][2] == "at") {
                    instructionOrder.push_back(i);
                    assessedInstructions.insert(locationInstructions[i][0]);
                }
            }

            // Then, remove other instructions IFF its dependencies are present too - do until everything is in assessedInstruction
            bool remaining = true;
            for (int n = 0; n < locationInstructions.size() && remaining; n++) {
                remaining = false;
                for (int j = 0; j < locationInstructions.size(); j++) {
                        remaining = true;
                        // Is it DistanceFrom or Between type
                        if (locationInstructions[j][2] == "between" && (
                            assessedInstructions.find(locationInstructions[j][3]) != assessedInstructions.end()
                            && assessedInstructions.find(locationInstructions[j][5]) != assessedInstructions.end()
                            || 
                            assessedInstructions.find(locationInstructions[j][0]) != assessedInstructions.end()
                            && assessedInstructions.find(locationInstructions[j][5]) != assessedInstructions.end()
                            || 
                            assessedInstructions.find(locationInstructions[j][0]) != assessedInstructions.end()
                            && assessedInstructions.find(locationInstructions[j][3]) != assessedInstructions.end()
                        )) {
                            instructionOrder.push_back(j);
                            assessedInstructions.insert(locationInstructions[j][0]);
                        }
                        if (locationInstructions[j][3] == "from"&& (
                            assessedInstructions.find(locationInstructions[j][0]) != assessedInstructions.end()
                            ||
                            assessedInstructions.find(locationInstructions[j][4]) != assessedInstructions.end()
                        )) {
                            instructionOrder.push_back(j);
                            assessedInstructions.insert(locationInstructions[j][0]);
                        }
                    }
            }

            // Build the locations map
            std::vector<std::string> instruction;
            for (int k = 0; k < instructionOrder.size(); k++) {
                instruction = locationInstructions[instructionOrder[k]];
                // Tree if potential instructions
                // If "at" instruction, straight-forward
                if (instruction[2] == "at") {
                    std::vector<std::string> coordinates = AoCUtils::InputFile::getDelimited2DArray(instruction[3], ',');
                    locations[instruction[0]] = {std::stoi(coordinates[0]), std::stoi(coordinates[1])};
                }
                // Between instructions require us to find if the "between" value is missing, or if an edge value is missing
                if (instruction[2] == "between" ) {
                    // Check if the "between" value is missing
                    if (locations.find(instruction[0]) == locations.end()) {
                        locations[instruction[0]] = {
                            ((locations[instruction[3]].first + locations[instruction[5]].first) / 2),
                            ((locations[instruction[3]].second + locations[instruction[5]].second) / 2)
                        };
                    }
                    if (locations.find(instruction[3]) == locations.end()) {
                        locations[instruction[3]] = {
                            (2 * (locations[instruction[0]].first) - locations[instruction[5]].first),
                            (2 * (locations[instruction[0]].second) - locations[instruction[5]].second)
                        };
                    }
                    if (locations.find(instruction[5]) == locations.end()) {
                        locations[instruction[5]] = {
                            (2 * (locations[instruction[0]].first) - locations[instruction[3]].first),
                            (2 * (locations[instruction[0]].second) - locations[instruction[3]].second)
                        };
                    }
                } else if (instruction[3] == "from") {
                    std::vector<std::string> coordinatesDelta = AoCUtils::InputFile::getDelimited2DArray(instruction[2], ',');
                    if (locations.find(instruction[0]) == locations.end()) {
                        int firstNumber = (coordinatesDelta[0][0] == '+') 
                            ? locations[instruction[4]].first + std::stoi(coordinatesDelta[0].substr(1)) 
                            : locations[instruction[4]].first - std::stoi(coordinatesDelta[0].substr(1));
                        int secondNumber = (coordinatesDelta[1][0] == '+') 
                            ? locations[instruction[4]].second + std::stoi(coordinatesDelta[1].substr(1)) 
                            : locations[instruction[4]].second - std::stoi(coordinatesDelta[1].substr(1));
                        locations[instruction[0]] = {firstNumber,secondNumber};
                    }
                    if (locations.find(instruction[4]) == locations.end()) {
                        int firstNumber = (coordinatesDelta[0][0] == '+') 
                            ? locations[instruction[0]].first + std::stoi(coordinatesDelta[0].substr(1)) 
                            : locations[instruction[0]].first - std::stoi(coordinatesDelta[0].substr(1));
                        int secondNumber = (coordinatesDelta[1][0] == '+') 
                            ? locations[instruction[0]].second - std::stoi(coordinatesDelta[1].substr(1)) 
                            : locations[instruction[0]].second + std::stoi(coordinatesDelta[1].substr(1));
                        locations[instruction[4]] = {firstNumber,secondNumber};
                    }
                }
            }
        }

        std::string part1() override {
            return std::to_string(locations["SHOVEL"].first) + "," + std::to_string(locations["SHOVEL"].second);
        }

        std::string part2() override {
            return std::to_string(locations["X"].first) + "," + std::to_string(locations["X"].second);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
