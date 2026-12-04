#include <AoCUtils/AoCUtils.h>
#include <iostream>
#include <string>

class Solution : public AoCUtils::Solution {

    static bool canGenerateNewBarcode(std::string corruptBarcode, int numInstructions) {
        // Strategy: see if, given the number of instructions x, if corruptBarcode[a] is a non-? value,
        // then every (a % x) value should be set to that value. If overwriting a non-? value, return False
        for (int i = 0; i < corruptBarcode.size(); i++)
            if (corruptBarcode[i] != '?')
                for (int j = i % numInstructions; j < corruptBarcode.size(); j += numInstructions)
                    if (corruptBarcode[j] != '?' && corruptBarcode[j] != corruptBarcode[i])
                        return false;

        return true;
    }


    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::string part1() override {
            AoCUtils::InputFile &challengeInput = challenge.input;

            int sumInstructions = 0;

            for (int i = 0; i < challengeInput.numberOfLines(); i++) {
                std::string corruptBarcode = challengeInput.getLine(i); int n;
                for (n = 1; n <= corruptBarcode.size(); n++) {
                    if (canGenerateNewBarcode(corruptBarcode, n)) {
                        sumInstructions += n;
                        break;
                    }
                }
            }

            return std::to_string(sumInstructions);
        }

        std::string part2() override {
            AoCUtils::InputFile &challengeInput = challenge.input;

            std::string combinedBarcode = "";

            for (int i = 0; i < challengeInput.numberOfLines(); i++)
                combinedBarcode += challengeInput.getLine(i);

            for (int n = 1; n <= combinedBarcode.size(); n++) {
                if (canGenerateNewBarcode(combinedBarcode, n)) {
                    return std::to_string(n);
                }
            }
            return "Could not find combination";
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
