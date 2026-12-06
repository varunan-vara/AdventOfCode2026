#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <unordered_set>
#include <sstream>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}
        /// Structure of reachableNumbers
        // [
        //    ["number", numberOfButtonPresses],
        //    ...
        // ]
        std::vector<std::string> buttons;

        // Applies a button press to a display (string)
        std::string processButtonPress(std::string currentNumber, std::string button) {
            if (button == "bksp") {
                currentNumber.pop_back();
                if (currentNumber.empty()) {
                    currentNumber = "0";
                } 
            } else if (button == "oct") {
                std::stringstream ss;

                ss << std::oct << std::stoll(currentNumber);

                currentNumber = ss.str();
            } else if (button[1] == '-') {
                for (int i = 0; i < currentNumber.size(); i++) {
                    if (currentNumber[i] == button[0]) {
                        currentNumber[i] = button[3];
                    }
                }
                currentNumber = std::to_string(std::stoll(currentNumber));
            } else if (button[0] == '/') {
                currentNumber = std::to_string(std::stoll(currentNumber) / std::stoll(button.substr(1)));
            } else if (button[0] == '*') {
                currentNumber = std::to_string(std::stoll(currentNumber) * std::stoll(button.substr(1)));
            } else {
                currentNumber = (currentNumber == "0") ? button : currentNumber + button;
            }
            return currentNumber;
        }

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;

            buttons = AoCUtils::InputFile::getDelimited2DArray(challengeInput.getLine(0), ' ');

            for (int i = 0; i < buttons.size(); i++) {
                buttons[i].erase(0,1);
                buttons[i].pop_back();
            }

        }

        std::string part1() override {
            std::string newNumber;
            std::vector<std::pair<std::string, int>> unassessedNumbers = {{"0", 0}};
            std::map<std::string, int> reachableNumbers;

            // While there are unassessed numbers, test by pressing microwave numbers, then add to map if they don't already exist
            while (unassessedNumbers.size() > 0) {
                // Max button presses can be 3 - check if more presses can be made
                if (unassessedNumbers[0].second < 3) {
                    // Press each button, see what happens
                    for (int n = 0; n < buttons.size(); n++) {
                        newNumber = processButtonPress(unassessedNumbers[0].first, buttons[n]);
                        // If displayed string is not in map, add to map
                        if (reachableNumbers.find(newNumber) == reachableNumbers.end()) {
                            unassessedNumbers.push_back({newNumber, unassessedNumbers[0].second + 1});
                        }
                    }
                }
                // Push currently assessed number to map, remove from unassessed
                reachableNumbers[unassessedNumbers[0].first] = unassessedNumbers[0].second;
                unassessedNumbers.erase(unassessedNumbers.begin());
            }

            int sum = 0;
            for (auto [display, buttonPresses]: reachableNumbers) {
                sum += std::stoll(display);
            }
            return std::to_string(sum);
        }

        std::string part2() override {
            std::string newNumber;
            // Optimization 1: Switch to queue data structure in CPP
            std::queue<std::string> unassessedNumbers;
            unassessedNumbers.push("0");

            // Optimization 2: Switch to set, as button presses don't matter anymore
            std::unordered_set<std::string> reachableNumbers;

            while (unassessedNumbers.size() > 0) {
                // Optimization 3: Add to compared-against set before starting, to avoid duplicates being checked 
                // (ie button press results in the same output as another combination not yet in set)
                reachableNumbers.insert(unassessedNumbers.front());
                for (int n = 0; n < buttons.size(); n++) {
                    newNumber = processButtonPress(unassessedNumbers.front(), buttons[n]);
                    if (newNumber.size() > 4) 
                        continue;
                    if (reachableNumbers.find(newNumber) == reachableNumbers.end()) {
                        unassessedNumbers.push(newNumber);
                    }
                }
                unassessedNumbers.pop();
            }

            int sum = 0;
            for (auto display: reachableNumbers) {
                sum += std::stoll(display);
            }
            return std::to_string(sum);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
