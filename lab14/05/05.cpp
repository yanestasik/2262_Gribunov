#include <algorithm>
#include <fstream>
#include <string>
#include <tuple>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    int n;
    if (!(in >> n))
        return 1;

    std::vector<std::tuple<std::string, int, int, int>> a;
    for (int i = 0; i < n; i++) {
        std::string s;
        int y, m, p;
        std::getline(in >> std::ws, s);
        if (!(in >> y >> m >> p))
            return 1;
        a.emplace_back(s, y, m, p);
    }

    std::stable_sort(a.begin(), a.end(), [](const auto &x, const auto &y) {
        return std::get<3>(x) < std::get<3>(y);
    });

    std::ofstream out("output.txt");
    out << n << '\n';
    for (const auto &[s, y, m, p] : a)
        out << s << '\n' << y << ' ' << m << ' ' << p << '\n';
}
