#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>
#include <map>

int main() {
    // number / occurences
    std::map<size_t, size_t> occ;

    size_t id;
    while (std::cin >> id) {
        occ[id]++;
    }

    std::vector<std::pair<size_t, size_t>> freq;
    freq.reserve(occ.size());
    for (const auto& [num, count] : occ) {
        freq.emplace_back(count, num);
    }

    // trier par fréquence
    std::sort(freq.rbegin(), freq.rend(), std::greater<>());

    // calcul le produit
    size_t product = std::accumulate(
        freq.begin(),
        freq.begin() + 3,
        size_t{1},
        [](size_t acc, const auto& pair) {
            return acc * pair.second;
        }
    );

    std::cout << product << std::endl;
}
