#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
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

  std::vector<std::string> matrix;
  while (std::getline(file, line)) {
    matrix.push_back(line);
  }
  int m = matrix.size();
  int n = matrix[0].size();

  std::set<std::pair<int, int>> s;
  for (int i = 0; i < m; i++)
  for (int j = 0; j < n; j++)
    if (matrix[i][j] == '#') s.insert({i, j});
  int ans = 0;
  for (auto& [x, y] : s) {
    for (auto& [a, b]: s) {
      if (x == a and y == b) continue;
      int diff_x = a - x;
      int diff_y = b - y;
      if ((s.count({a - diff_y, b + diff_x}) && s.count({x - diff_y, y  + diff_x}))) ans++;
    }
  }

  std::cout << s.size() << std::endl;
  std::cout << "dimeneions are " << m << " " << n << std::endl;
  file.close();


 


  std::cout << "ans is " << ans << std::endl;

  return 0;
}
