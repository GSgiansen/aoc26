#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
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

std::vector<std::vector<int>>
shelter_dist(std::set<std::pair<int, int>> &shelters,
             std::vector<std::string> &mat) {
  int m = mat.size();
  int n = mat[0].size();
  std::vector<std::vector<int>> dist(m, std::vector<int>(n, -1));
  std::queue<std::pair<int, int>> q;
  for (auto s : shelters) {
    dist[s.first][s.second] = 0;
    q.push(s);
  }
  std::vector<std::pair<int, int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
  while (!q.empty()) {
    auto [x, y] = q.front();
    q.pop();
    for (auto [dx, dy] : dir) {
      int nx = x + dx;
      int ny = y + dy;
      if (nx < 0 || nx >= m || ny < 0 || ny >= n || mat[nx][ny] == '#' ||
          dist[nx][ny] != -1)
        continue;
      dist[nx][ny] = dist[x][y] + 1;
      q.push({nx, ny});
    }
  }
  return dist;
}

int worst_dist(const std::set<std::pair<int, int>> &sp,
               const std::vector<std::vector<int>> &dist) {
  int worst = 0;
  for (auto [x, y] : sp) {
    if (dist[x][y] == -1)
      return -1;
    worst = std::max(worst, dist[x][y]);
  }
  return worst;
}

int bfs_2(std::set<std::pair<int, int>> start,
          std::set<std::pair<int, int>> &shelters,
          std::vector<std::string> &mat) {
  // apply all the movmeents on the robot

  int m = mat.size();
  int n = mat[0].size();
  std::vector<std::vector<int>> dist = shelter_dist(shelters, mat);
  std::priority_queue<
      std::tuple<int, int, std::set<std::pair<int, int>>>,
      std::vector<std::tuple<int, int, std::set<std::pair<int, int>>>>,
      std::greater<std::tuple<int, int, std::set<std::pair<int, int>>>>>
      q;
  // each state represents the commands applied to the robots
  std::set<std::set<std::pair<int, int>>> seen = {};
  seen.insert(start);

  std::vector<std::pair<int, int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
  q.push({worst_dist(start, dist), 0, start});
  while (!q.empty()) {
    auto [f, count, sp] = q.top();
    q.pop();
    bool done = true;
    for (auto &p : sp)
      if (!shelters.count(p)) {
        done = false;
        break;
      }
    if (done)
      return count;

    seen.insert(sp);
    for (auto [x, y] : dir) {

      std::set<std::pair<int, int>> temp = {};
      for (auto p : sp) {

        int dx = x + p.first;
        int dy = y + p.second;
        if (dx < 0 || dx >= m || dy < 0 || dy >= n || mat[dx][dy] == '#') {
          temp.insert(p);
        } else {
          temp.insert({dx, dy});
        }
      }
      if (seen.count(temp))
        continue;
      int w = worst_dist(temp, dist);
      if (w == -1)
        continue;
      seen.insert(temp);
      q.push({count + 1 + w, count + 1, temp});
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
    ans += bfs_2(starts, shelters, mat);
    std::cout << "Ans is " << ans << std::endl;
    global_ans *= ans;
  }
  std::cout << "Globale ans is " << global_ans << std::endl;
}
