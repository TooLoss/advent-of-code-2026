#include <map>
#include <iostream>
#include <string>
#include <algorithm>

size_t travel(std::string& line, std::string& program) {
    size_t travel{0};
    for (auto el : program) {
        if (el == line[travel % line.size()]) {
            travel++;
        }
        while (el != line[travel % line.size()]) {
            travel++;
        }
    }
    return travel;
}

int main() {
    // récupérer le chemin
    std::string line;
    std::cin >> line;

    // récupérer le programme du robot
    std::string program;
    std::cin >> program;

    const std::map<char, size_t> mapping = {
        {'r', 1},
        {'o', 6},
        {'y', 5},
        {'g', 4},
        {'b', 3},
        {'v', 2},
    };

    std::sort(
        program.begin(), program.end(),
        [&mapping](char a, char b) {
            return mapping.at(a) < mapping.at(b);
        }
    );

    std::cout << program << std::endl;

    // std::vector<char> chars;
    // chars.reserve(program.size());
    // for (auto el : program) {
    //     chars.emplace_back(el);
    // }


    std::cout << travel(line, program) << std::endl;

}
