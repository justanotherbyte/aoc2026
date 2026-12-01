#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>

int find_max(std::unordered_map<int, int> &u) {
  auto a =
      std::min_element(u.begin(), u.end(), [](const auto &a, const auto &b) {
        return a.second < b.second;
      }); // change to std::max_element for the first part

  int first = a->first;
  u.erase(a);
  return first;
}

int main() {
  std::ifstream f("inputs/day_1.txt");

  if (!f.is_open()) {
    std::cout << "Couldn't open file" << std::endl;
  }

  std::unordered_map<int, int> u = {};

  int n;
  while (f >> n) {
    u[n]++;
  }

  int ans = 1;

  for (int i = 0; i < 3; i++) {
    ans *= find_max(u);
  }

  std::cout << ans << std::endl;
}
