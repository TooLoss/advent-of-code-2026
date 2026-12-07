#include <map>
#include <iostream>
#include <string>
#include <stack>

size_t relative_travel(std::stack<char>& stack, std::map<char, size_t>& program) {
    while (const char& p = stack.top()) {
        if (program[p] > 0) {
            program[p]--;
            stack.
            return stack.size();
        }
        stack.pop();
    }
    return 0;
}

size_t travel(std::string& line, std::map<char, size_t>& program) {
    std::map<char, bool> map;

    size_t remaining{program.size()};
    size_t count{0};
    size_t add{0};

    std::stack<char> stack;
    for (auto el : line) {
        if (!map.contains(el)) {
            remaining--;
            map[el] = true;
        }

        // ajoute le chemin dans la stack
        stack.push(el);
        add++;

        if (remaining <= 0) {
            const char& p = stack.top();
            bool founded = false;
            while (stack.top()) {

                stack.pop();
            }
            stack.pop();
            if (map[p] > 0) {
                map[p] -= 1;
            } else {}
        }
    }

    return count;
}

int main() {
    std::map<char, size_t> program_count;

    // récupérer le chemin
    std::string line;
    std::cin >> line;

    // récupérer le programme du robot
    std::string program;
    std::cin >> program;

    for (auto el : program) {
        program_count[el]++;
    }

    std::cout << travel(line, program_count) << std::endl;

}
