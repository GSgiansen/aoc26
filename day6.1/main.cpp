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
std::set<std::string>
bfs(std::string start,
    const std::map<std::string, std::set<std::string>> &nodes, int length) {
  std::set<std::string> seen;
  std::set<std::string> reached;
  std::queue<std::pair<std::string, int>> q;
  q.push({start, 0});
  seen.insert(start);

  while (!q.empty()) {
    auto [curr, steps] = q.front();
    q.pop();

    if (steps == length) {
      reached.insert(curr);
      std::cout << "reached for " << curr << std::endl;
      continue;
    }
    auto it = nodes.find(curr);
    if (it == nodes.end())
      continue;
    for (auto &nxt : it->second) {
      if (seen.insert(nxt).second)
        q.push({nxt, steps + 1});
    }
  }

  return reached;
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
  std::map<std::string, std::set<std::string>> nodes;
  while (std::getline(file, line)) {
    auto parts = split(line, '-');
    for (auto &nxt : split(parts[1], ',')) {
      nodes[parts[0]].insert(nxt);
      nodes[nxt].insert(parts[0]);
    }
  }

  std::map<std::string, int> edges;
  // kleep track of the edges
  for (auto &[id, nxts] : nodes) {

    for (auto &nxt : nxts) {
      edges[id] += 1;
      edges[nxt] += 1;
      // std::cout << "increment for id of " << id << " nxt is " << nxt
      //           << std::endl;
    }
  }
  int side = std::lround(std::sqrt(nodes.size()));

  /* for (const auto &[id, count] : edges) {

    // std::cout << "id of " << id << " count of " << count << std::endl;
    if (nodes[id].size() == 0) continue;
    int first_nxt = edges[nodes[id][0]];
    bool flag = true;
    if (edges[id] != 4) flag = false;
    for (const auto &nxt : nodes[id]) {
      if (edges[nxt] != first_nxt) {
        flag = false;
      }
    }
  }
  */

  std::vector<std::string> corners;

  for (const auto &[id, adj] : nodes) {
    if (adj.size() == 2)
      corners.push_back(id);
  }
  std::cout << "num of corners is " << corners.size() << std::endl;
  int ans = 0;
  std::cout << "first cortner is " << corners[0] << " second is " << corners[1]
            << std::endl;
  std::set<std::string> result = bfs(corners[0], nodes, side - 1);
  for (size_t i = 1; i < corners.size(); i++) {
    std::set<std::string> s = bfs(corners[i], nodes, side - 1);
    std::set<std::string> tmp;
    std::set_intersection(result.begin(), result.end(), s.begin(), s.end(),
                          std::inserter(tmp, tmp.begin()));
    result = tmp;
  }

  std::cout << "ans is " << *result.begin() << std::endl;
  return 0;
}
