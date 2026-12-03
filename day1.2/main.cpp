#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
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

  std::unordered_map<int, int> nums;

  while (std::getline(file, line)) {
    std::cout << line << std::endl;
    nums[std::stoi(line)] += 1;
  }

  file.close();

  std::vector<std::pair<int, int>> vec(nums.begin(), nums.end());

  std::sort(vec.begin(), vec.end(),
            [](const auto &a, const auto &b) { return a.second <  b.second; });

  std::cout << "first is  " << vec[0].first << " second is " <<  vec[1].first << " third is " << vec[2].first << std::endl;
  std::cout << "total is " <<  vec[0].first * vec[1].first *  vec[2].first << std::endl;
  return 0;
}
