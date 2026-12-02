#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <unordered_map>

// r = 0
// o = 1
// y = 2
// g = 3
// b = 4
// v = 5
const std::string PATTERN = "roygbv";
const int PATTERN_SIZE = PATTERN.size();

int find_next(char c, int pos) {
  int target_char_pos = PATTERN.find(c);

  if (pos == target_char_pos) {
    return 6;
  }

  if (pos < target_char_pos) {
    return target_char_pos - pos;
  }

  if (pos > target_char_pos) {
    return (PATTERN_SIZE - pos) + target_char_pos;
  }

  std::exit(-1);
}

int find_distance(std::string &program) {
  int distance = 0;
  int current_pos = 0;

  for (char c : program) {
    int d = find_next(c, current_pos);
    distance += d;

    current_pos += d;
    if (current_pos >= PATTERN_SIZE) {
      current_pos = current_pos - PATTERN_SIZE;
    }
  }

  return distance;
}

int shuffle(std::string &program) {
  std::unordered_map<char, int> counts;
  for (char c : program) {
    counts[c]++;
  }
  std::string groups[6];

  std::string grouped = "";
  int gi = 0;

  for (const auto &pair : counts) {
    char c = pair.first;
    int count = pair.second;

    for (int i = 0; i < count; i++) {
      grouped += c;
    }

    groups[gi] = grouped;
    gi++;
    grouped.clear();
  }

  int largest_distance = 0;

  do {
    std::string buf = "";
    for (int j = 0; j < 6; j++) {
      buf += groups[j];
    }

    int t_distance = find_distance(buf);
    if (t_distance > largest_distance) {
      largest_distance = t_distance;
    }
  } while (std::next_permutation(std::begin(groups), std::end(groups)));

  return largest_distance;
}

int main() {
  std::ifstream f("inputs/day_2.txt");
  if (!f.is_open()) {
    std::cout << "Could not open file" << std::endl;
  }

  std::string input;
  std::getline(f, input);

  std::cout << find_distance(input) << std::endl;

  std::string t = "vrvbvg";
  std::cout << shuffle(input) << std::endl;
}
