#include <AoCUtils/AoCUtils.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

class Solution : public AoCUtils::Solution {
    public:
        // Do not change the following constructor
        Solution(AoCUtils::Challenge &c) : AoCUtils::Solution(c) {}
        std::vector<std::map<std::string, double>> equations;

        // Optional: parse the input into members here, so part1 and part2 only solve (and
        // --bench can time parsing separately). Assign members rather than appending to them
        void parse() override {
            AoCUtils::InputFile &challengeInput = challenge.input;
            // Store identified expressions of values. 
            // expressions[a] shows the expression for vector a
            // expressions[a][b] shows the scalar coefficient C for vector b in equation for vector a --> a = Cb + ...
            // expressions[a]["x"] shows the x component of the vector a
            // expressions[a]["y"] shows the y component of the vector a
            // 
            // ONLY WORKS IF input.txt CONTAINS ALL CAPS LOCATION NAMES (as per the aoc problem)
            std::vector<std::vector<std::string>> locationInstructions = challengeInput.getDelimited2DArray(' ');

            // One equation per line; each map's terms add up to 0, e.g. "A is +1,+2 from B" --> {A: -1, B: 1, x: 1, y: 2}
            equations.clear();
            solved.clear();
            isSolved = false;
            for (const auto &line : locationInstructions) {
                std::map<std::string, double> eq;
                eq[line[0]] -= 1;
                if (line[2] == "between") {
                    eq[line[3]] += 0.5;
                    eq[line[5]] += 0.5;
                } else {
                    bool isAt = line[2] == "at";
                    if (!isAt) eq[line[4]] += 1;
                    auto c = AoCUtils::InputFile::getDelimited2DArray(line[isAt ? 3 : 2], ',');
                    eq["x"] = std::stoi(c[0]);
                    eq["y"] = std::stoi(c[1]);
                }
                equations.push_back(eq);
            }
            
        }

        // Old strategy was to create a DAG - only works if the dependencies can be demonstrated with a DAG
        // New strategy: Create an expression that can be solved later, and keep substituting until every value
        // in the expression is numerical.
        using Expr = std::map<std::string, double>;
        // solved[a] = expression for a; it never mentions a name that has its own entry
        std::map<std::string, Expr> solved;
        bool isSolved = false;

        // Replaces `name` in e with the expression r
        static void substitute(Expr &e, const std::string &name, const Expr &r) {
            auto it = e.find(name);
            if (it == e.end()) return;
            double k = it->second;
            e.erase(it);
            for (const auto &[term, coeff] : r) e[term] += k * coeff;
            // Drop terms that cancelled out (doubles leave tiny leftovers)
            for (auto t = e.begin(); t != e.end();) t = (std::abs(t->second) < 1e-9) ? e.erase(t) : std::next(t);
        }

        void solveAll() {
            for (Expr eq : equations) {
                for (const auto &[name, def] : solved) substitute(eq, name, def);

                // Pick one unknown to solve for; none left means the line told us nothing new
                auto p = std::find_if(eq.begin(), eq.end(), [](const auto &t) { return t.first != "x" && t.first != "y"; });
                if (p == eq.end()) continue;

                std::string name = p->first;
                double k = p->second;
                Expr def;
                for (const auto &[term, coeff] : eq) if (term != name) def[term] = -coeff / k;

                for (auto &[other, expr] : solved) substitute(expr, name, def);
                solved[name] = def;
            }
        }

        std::pair<int,int> findCoordinatesOfLocation (std::string location) {
            if (!isSolved) { solveAll(); isSolved = true; }
            auto it = solved.find(location);
            if (it == solved.end()) throw std::runtime_error(location + " is not pinned down by the input");
            for (const auto &[term, coeff] : it->second)
                if (term != "x" && term != "y") throw std::runtime_error(location + " is not pinned down by the input");
            return {(int)std::llround(it->second["x"]), (int)std::llround(it->second["y"])};
        }

        std::string part1() override {
            auto [x, y] = findCoordinatesOfLocation("SHOVEL");
            return std::to_string(x) + "," + std::to_string(y);
        }

        std::string part2() override {
            auto [x, y] = findCoordinatesOfLocation("X");
            return std::to_string(x) + "," + std::to_string(y);
        }
};

int main (int argc, char *argv[]) {
    // Lines below setup the solution and run - modify functions above for part 1 and 2 code
    AoCUtils::Challenge challenge = AoCUtils::getChallenge(argc, argv);
    Solution solution(challenge);
    return solution.run();
}
