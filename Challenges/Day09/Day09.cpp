#include <AoCUtils/AoCUtils.h>
#include <iostream>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}

        std::vector<std::vector<char>> traceGrid;

        long long partOneAnswer = 0, partTwoAnswer = 0;

                uint8_t connections(int x_index, int y_index) {
            // top left is 0,0
            // x index goes left
            // y index goes down
            // therefore, traceGrid[y][x]

            uint8_t upMask =    (y_index > 0                        && (traceGrid[y_index - 1][x_index] == '|' || traceGrid[y_index - 1][x_index] == '7' || traceGrid[y_index - 1][x_index] == 'F' || traceGrid[y_index - 1][x_index] == '.')) ? 0b1000 : 0;
            uint8_t rightMask = (x_index < traceGrid[0].size() - 1  && (traceGrid[y_index][x_index + 1] == '-' || traceGrid[y_index][x_index + 1] == '7' || traceGrid[y_index][x_index + 1] == 'J' || traceGrid[y_index][x_index + 1] == '.')) ? 0b0100 : 0;
            uint8_t downMask =  (y_index < traceGrid.size() - 1     && (traceGrid[y_index + 1][x_index] == '|' || traceGrid[y_index + 1][x_index] == 'L' || traceGrid[y_index + 1][x_index] == 'J' || traceGrid[y_index + 1][x_index] == '.')) ? 0b0010 : 0;
            uint8_t leftMask =  (x_index > 0                        && (traceGrid[y_index][x_index - 1] == '-' || traceGrid[y_index][x_index - 1] == 'L' || traceGrid[y_index][x_index - 1] == 'F' || traceGrid[y_index][x_index - 1] == '.')) ? 0b0001 : 0;

            return upMask | rightMask | downMask | leftMask;
        }

        uint8_t priorityConnections(int x_index, int y_index) {
            // top left is 0,0
            // x index goes left
            // y index goes down
            // therefore, traceGrid[y][x]

            uint8_t upMask =    (y_index > 0                        && (traceGrid[y_index - 1][x_index] == '|' || traceGrid[y_index - 1][x_index] == '7' || traceGrid[y_index - 1][x_index] == 'F')) ? 0b1000 : 0;
            uint8_t rightMask = (x_index < traceGrid[0].size() - 1  && (traceGrid[y_index][x_index + 1] == '-' || traceGrid[y_index][x_index + 1] == '7' || traceGrid[y_index][x_index + 1] == 'J')) ? 0b0100 : 0;
            uint8_t downMask =  (y_index < traceGrid.size() - 1     && (traceGrid[y_index + 1][x_index] == '|' || traceGrid[y_index + 1][x_index] == 'L' || traceGrid[y_index + 1][x_index] == 'J')) ? 0b0010 : 0;
            uint8_t leftMask =  (x_index > 0                        && (traceGrid[y_index][x_index - 1] == '-' || traceGrid[y_index][x_index - 1] == 'L' || traceGrid[y_index][x_index - 1] == 'F')) ? 0b0001 : 0;

            return upMask | rightMask | downMask | leftMask;
        }

        char getTraceType(uint8_t connectionByte) {
            if (connectionByte == 0b0011) {
                return '7';
            }
            if (connectionByte == 0b0101) {
                return '-';
            }
            if (connectionByte == 0b0110) {
                return 'F';
            }
            if (connectionByte == 0b1001) {
                return 'J';
            }
            if (connectionByte == 0b1010) {
                return '|';
            }
            if (connectionByte == 0b1100) {
                return 'L';
            }
            return '0';
        }

        long long getPrintTime(int x_index, int y_index) {
            long long basePrintTime = (traceGrid[y_index][x_index] == '|') ? 2 : 
                            (traceGrid[y_index][x_index] == '-') ? 3 : 
                            (traceGrid[y_index][x_index] == 'F') ? 5 : 
                            (traceGrid[y_index][x_index] == '7') ? 7 : 
                            (traceGrid[y_index][x_index] == 'L') ? 11 :
                            (traceGrid[y_index][x_index] == 'J') ? 13 : 0;
            if (basePrintTime == 0) {return 0;}
            return basePrintTime * (1 + y_index + (x_index * 1000));
        }

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            traceGrid = challengeInput.get2DArray();
            ////////////////////////////////////////////////
            //                                            //
            //                   Part 1                   //
            //                                            //
            ////////////////////////////////////////////////
            uint8_t tempForcedConnectionsStore;
            char tempTraceStore;
            bool change = true;
            while (change == true) {
                change = false;
                for (int y = 0; y < traceGrid.size(); y++) {
                    for (int x = 0; x < traceGrid[y].size(); x++) {
                        // Step 1: Check 'forced connections'
                        tempTraceStore = traceGrid[y][x];
                        tempForcedConnectionsStore = priorityConnections(x,y);
                        // Check for broken connections that have only two connections available
                        if (tempTraceStore == '.' && __builtin_popcount(tempForcedConnectionsStore) == 2) {
                            change = true;
                            traceGrid[y][x] = getTraceType(tempForcedConnectionsStore);
                        }

                        // Step 2: Check 'maybe' connections (aka '.' cells count)
                        tempTraceStore = traceGrid[y][x];
                        tempForcedConnectionsStore = connections(x,y);
                        // Check for broken connections that have only two connections available
                        if (tempTraceStore == '.' && __builtin_popcount(tempForcedConnectionsStore) == 2) {
                            change = true;
                            traceGrid[y][x] = getTraceType(tempForcedConnectionsStore);
                        }
                    }
                }
            }
            for (int j = 0; j < traceGrid.size(); j++) {
                for (int i = 0; i < traceGrid[j].size(); i++) {
                    partOneAnswer += getPrintTime(i,j);
                }
            }

            ////////////////////////////////////////////////
            //                                            //
            //                   Part 2                   //
            //                                            //
            ////////////////////////////////////////////////

            // Strategy - start at index 0,0 - walk through each tile until the 
            // current index is 0,0 again. Then check it any . tiles are left, 
            // something is wrong. 
            //
            // Keep track of assumption tiles - walk back and change the last assumption
        }

        std::string part1() override {
            return std::to_string(partOneAnswer);
        }

        std::string part2() override {
            // Based on how part 1 and 2 run, part 1 already made the obvious fixes - proceed to guessing and checking...
            return std::to_string(partTwoAnswer);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
