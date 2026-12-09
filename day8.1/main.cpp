#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <queue>
std::vector<std::string> split(const std::string &line, char delimiter) {
  std::vector<std::string> tokens;
  std::stringstream ss(line);
  std::string token;

  while (std::getline(ss, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}

int main(int argc, char *argv[]) {

  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <filename>\n";
    return 1;
  }

  std::ifstream file(argv[1]);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open '" << argv[1] << "'\n";
    return 1;
  }
  std::string line;
  int count = 0;
  std::string seed;
  long long start = 0;
  int length = 0;
  while (std::getline(file, line)) {
    if (count == 0) {
      auto c = split(line, ' ');
      seed = c[1];
    }
    else if (count == 1) {
      auto c = split(line, ' ');
      std::cout << c[2] << std::endl;
      start = std::stoi(c[2]);
    } else if (count == 2) {

      auto c = split(line, ' ');
      length = std::stoi(c[2]);
    }
    count++;
  }
  // std::cout << "Seed is " << seed << " with " << start << " and " << length
           //  << std::endl;
  int curr_ptr = 0;
  int incre = 1;
  std::cout << "Seed is " << seed << " with " << start << " and " << length
           << std::endl;
  while (seed.size() <= start) {
    //std::cout << "curr_ptr is " << curr_ptr << " and " << incre;
    std::string sub = seed.substr(curr_ptr, incre);
    std::reverse(sub.begin(), sub.end());
    curr_ptr += 1;
    incre++;
    seed.append(sub);
    //std::cout << "Seed is now " << seed << std::endl;
  }
  std::cout << "Final ans is " << seed.substr(start - 1, length) << std::endl;
  return 0;
}
