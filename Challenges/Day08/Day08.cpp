#include <AoCUtils/AoCUtils.h>
#include <iostream>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::string seed;
        long long passwordStart, passwordLength;

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            std::vector<std::vector<std::string>> ci2D = challengeInput.getDelimited2DArray(' ');
            seed = ci2D[0][1];
            passwordStart = std::stoll(ci2D[1][2]);
            passwordLength = std::stoll(ci2D[2][2]);
        }

        char getCharacterFromIndex(long long index) {
            // Instead of risking memory running out, let's recreate the password backwards
            // let x = len(seed), on the extended seed, exSeed[x] = exSeed[0], 
            // exSeed[x+1] = exSeed[2], exSeed[x+3] = exSeed[4], exSeed[x+6] = exSeed[6] ...
            // The pattern for this sequence is x[n] = x[n - 1] + n, so let's find the last x[n] before
            // the start of the password
            if (index < seed.size()) {
                return seed[index];
            }

            long long characterSeedIndex = seed.size(), i = 0;

            for (; i + characterSeedIndex <= index; i++) {
                characterSeedIndex += i;
            }

            // The value at characterSeedIndex = (i - 1) * 2
            // Therefore, find the difference between index and characterSeedIndex, then work recursively
            return getCharacterFromIndex((i - 1) * 2 - index + characterSeedIndex);

        }

        std::string part1() override {
            std::string password = "";
            for (int i = 0; i < passwordLength; i++) {
                password += getCharacterFromIndex(passwordStart - 1 + i);
            }
            return password;
        }

        std::string part2() override {
            std::string password = "";
            for (int i = 0; i < passwordLength; i++) {
                password += getCharacterFromIndex(100000000000000 + passwordStart - 1 + i);
            }
            return password;
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
