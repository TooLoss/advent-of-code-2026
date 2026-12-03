#include <cstdint>
#include <string>
#include <vector>
#include <iostream>

class Matrix {
private:
    std::vector<uint8_t> flat_matrix;
    size_t size_x;
    size_t size_y;

    size_t to_coord(size_t i, size_t j) const {
        return i + size_x * j;
    }

public:
    Matrix(size_t i, size_t j) {
        flat_matrix.resize(i*j);
        size_x = i;
        size_y = j;
    }

    Matrix(std::vector<std::string>& input, char t) {
        size_x = input[0].size();
        size_y = input.size();
        flat_matrix.reserve(size_x*size_y);

        for (auto el : input) {
            for (auto ch : el) {
                if (ch == t) {
                    flat_matrix.emplace_back(1);
                } else {
                    flat_matrix.emplace_back(0);
                }
            }
        }
    }

    void set(size_t i, size_t j, uint8_t v) {
        flat_matrix[to_coord(i, j)] = v;
    }

    uint8_t get(size_t i, size_t j) const {
        return flat_matrix[to_coord(i, j)];
    }

    void print() const {
        for (size_t i{0}; i < size_x; i++) {
            for(size_t j{0}; j < size_y; j++) {
                std::cout << (int) flat_matrix[to_coord(i, j)] << ' ';
            }
            std::cout << std::endl;
        }
    }

    bool in_range(size_t i, size_t j) const {
        return i < size_x && j < size_y;
    }

    size_t get_x() const {
        return size_x;
    }

    size_t get_y() const {
        return size_y;
    }
};

std::vector<uint8_t> diagonal(const Matrix& m, size_t cx = 0, size_t cy = 0) {
    if (cx >= m.get_x() || cy >= m.get_y()) {
        return {};
    }

    const size_t len = std::min(m.get_x() - cx, m.get_y() - cy);
    
    std::vector<uint8_t> diag;
    diag.reserve(len);

    for (size_t i = 0; i < len; ++i) {
        diag.push_back(m.get(cx + i, cy + i));
    }

    return diag;
}

size_t analyze_square(const Matrix& m, const std::vector<uint8_t>& d, size_t cx, size_t cy) {
    std::vector<size_t> roots;
    size_t count{0};

    roots.reserve(d.size());

    for (size_t i{0}; i < d.size(); i++) {
        if (d[i] > 0) {
            for (size_t root : roots) {
                size_t len = i - root;
                if (m.get(cx + root, cy + root + len) > 0 && 
                    m.get(cx + root + len, cy + root) > 0) {
                    count++;
                }
            }
            roots.push_back(i);
        }
    }

    return count;
}

int main() {
    std::vector<std::string> inputs;

    std::string line;
    while(std::cin >> line) {
        inputs.emplace_back(line);
    }

    Matrix matrix{inputs, '#'};
    size_t count{0};

    for (size_t x{0}; x + 1 < matrix.get_x(); x++) {
        auto d = diagonal(matrix, x, 0);
        count += analyze_square(matrix, d, x, 0);
    }

    for (size_t y{1}; y + 1 < matrix.get_y(); y++) {
        auto d = diagonal(matrix, 0, y);
        count += analyze_square(matrix, d, 0, y);
    }

    std::cout << count << std::endl;
}
