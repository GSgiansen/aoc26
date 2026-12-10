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
int bfs(std::pair<int, int> start, std::set<std::pair<int, int>> &shelters,
        std::vector<std::string> &mat) {
  // find the nearest shelter for a point
  int m = mat.size();
  int n = mat[0].size();
  std::queue<std::pair<std::pair<int, int>, int>> q;
  std::set<std::pair<int, int>> seen = {};
  seen.insert(start);

  std::vector<std::pair<int, int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
  q.push({start, 0});
  while (!q.empty()) {
    auto [p, count] = q.front();
    q.pop();
 
    if (shelters.count(p)) {

      return count;
    }
    seen.insert(p);
    for (auto [x, y] : dir) {
      int dx = x + p.first;
      int dy = y + p.second;
      if (dx < 0 || dx >= m || dy < 0 || dy >= n || seen.count({dx, dy}) ||
          mat[dx][dy] == '#')
        continue;
      q.push({{dx, dy}, count + 1});
    }
  }
  std::cout << "Cant find!" << std::endl;
  return -1;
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
  std::vector<std::string> matric;
  std::vector<std::vector<std::string>> matrices;
  while (std::getline(file, line)) {
    if (line.empty()) {
      if (!matric.empty()) {
        matrices.push_back(std::move(matric));
        matric.clear();
      }
    } else {
      matric.push_back(line);
    }
  }
  if (!matric.empty())
    matrices.push_back(matric);
  // isnt this just APSP with floyd
  // jsut run bfs per point to the shelter, exit once done
  long long global_ans = 1;
  for (auto mat : matrices) {
    int m = mat.size();
    int n = mat[0].size();
    std::cout << "Dimenstions are " << m << " X " << n << std::endl;
    std::set<std::pair<int, int>> shelters;
    std::set<std::pair<int, int>> starts;
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        if (mat[i][j] == '@')
          starts.insert({i, j});
        if (mat[i][j] == 'S')
          shelters.insert({i, j});
      }
    }
    int ans = 0;
    for (auto &start : starts) {
      ans += bfs(start, shelters, mat);
    }
    std::cout << "Ans is " << ans << std::endl;
    global_ans *= ans;
  }
  std::cout << "Globale ans is " << global_ans << std::endl;
}
