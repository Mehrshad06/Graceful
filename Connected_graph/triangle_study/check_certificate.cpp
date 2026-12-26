// Independent checker: rotate ordinary count triples and count new edges.
// This file does not include or call the certificate builder.
#include <algorithm>
#include <array>
#include <bitset>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

using State = std::array<int, 4>;
using Triple = std::array<int, 3>;
using Mask = std::bitset<1369>;

Triple expand(int first, int second) {
    int offset = -std::min({first, second, 0});
    return {first + offset, second + offset, offset};
}

bool bounded(const State& state, int limit) {
    for (int start : {0, 2}) {
        auto counts = expand(state[start], state[start + 1]);
        if (*std::max_element(counts.begin(), counts.end())
            - *std::min_element(counts.begin(), counts.end()) > limit) {
            return false;
        }
    }
    return true;
}

State combine(const State& left, const State& right,
              int operation, int leftColor, int rightColor) {
    auto leftVertices = expand(left[0], left[1]);
    auto leftEdges = expand(left[2], left[3]);
    auto rightVertices = expand(right[0], right[1]);
    auto rightEdges = expand(right[2], right[3]);
    Triple vertices{}, edges{};
    for (int color = 0; color < 3; ++color) {
        vertices[(color + leftColor) % 3] += leftVertices[color];
        vertices[(color + rightColor) % 3] += rightVertices[color];
        edges[(color + 2 * leftColor) % 3] += leftEdges[color];
        edges[(color + 2 * rightColor) % 3] += rightEdges[color];
    }
    if (operation == 0) {
        --vertices[0];
    } else if (operation == 1) {
        ++edges[rightColor];
    } else {
        ++vertices[0];
        ++edges[leftColor];
        ++edges[rightColor];
        ++edges[(leftColor + rightColor) % 3];
    }
    return {vertices[0] - vertices[2], vertices[1] - vertices[2],
            edges[0] - edges[2], edges[1] - edges[2]};
}

int main(int argc, char** argv) {
    try {
        if (argc != 2) {
            throw std::runtime_error("Pass certificate.txt as the only argument");
        }
        std::ifstream input(argv[1]);
        int rowCount;
        if (!(input >> rowCount) || rowCount < 1 || rowCount > 2000) {
            throw std::runtime_error("Invalid certificate header");
        }
        std::vector<std::vector<State>> rows(rowCount);
        std::map<State, int> indices;
        bool hasSeed = false;
        for (auto& row : rows) {
            int count;
            if (!(input >> count) || count < 1 || count > 1369) {
                throw std::runtime_error("Invalid row length");
            }
            bool hasBalanced = false;
            for (int i = 0; i < count; ++i) {
                State state;
                for (int& value : state) {
                    if (!(input >> value)) {
                        throw std::runtime_error("Truncated certificate");
                    }
                }
                if (!bounded(state, 3)) {
                    throw std::runtime_error("State outside bound three");
                }
                hasBalanced |= bounded(state, 1);
                row.push_back(state);
                indices.emplace(state, 0);
            }
            if (!hasBalanced) {
                throw std::runtime_error("Row has no balanced state");
            }
            hasSeed |= row.size() == 1 && row[0] == State{1, 0, 0, 0};
        }
        input >> std::ws;
        if (!hasSeed || !input.eof() || indices.size() > 1369) {
            throw std::runtime_error("Missing singleton seed or extra input");
        }
        std::vector<State> states;
        for (auto& [state, index] : indices) {
            index = static_cast<int>(states.size());
            states.push_back(state);
        }
        std::vector<Mask> targets;
        std::vector<std::vector<int>> rowIndices;
        for (const auto& row : rows) {
            Mask target;
            std::vector<int> items;
            for (const auto& state : row) {
                int index = indices.at(state);
                target.set(index);
                items.push_back(index);
            }
            targets.push_back(target);
            rowIndices.push_back(items);
        }
        using Outputs = std::array<std::vector<int>, 3>;
        std::vector<Outputs> transitions(states.size() * states.size());
        for (int i = 0; i < static_cast<int>(states.size()); ++i) {
            for (int j = 0; j < static_cast<int>(states.size()); ++j) {
                auto& outputs = transitions[i * states.size() + j];
                for (int operation = 0; operation < 3; ++operation) {
                    int leftChoices = operation == 2 ? 3 : 1;
                    int rightChoices = operation == 0 ? 1 : 3;
                    for (int a = 0; a < leftChoices; ++a) {
                        for (int b = 0; b < rightChoices; ++b) {
                            State result = combine(states[i], states[j], operation, a, b);
                            auto found = indices.find(result);
                            if (found != indices.end()) {
                                outputs[operation].push_back(found->second);
                            }
                        }
                    }
                }
            }
        }
        int checked = 0;
        for (const auto& left : rowIndices) {
            for (const auto& right : rowIndices) {
                for (int operation = 0; operation < 3; ++operation) {
                    Mask output;
                    for (int i : left) {
                        for (int j : right) {
                            for (int index : transitions[i * states.size() + j][operation]) {
                                output.set(index);
                            }
                        }
                    }
                    bool covered = std::any_of(targets.begin(), targets.end(),
                        [&](const Mask& target) { return (target & output) == target; });
                    if (!covered) {
                        throw std::runtime_error("A closure condition failed");
                    }
                    ++checked;
                }
            }
        }
        std::cout << "PASS: " << rowCount << " rows, " << states.size()
                  << " distinct states, " << checked << " closure checks.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
