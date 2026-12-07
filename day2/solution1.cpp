#include <iostream>
#include <string>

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

    std::cout << travel(line, program) << std::endl;

}
