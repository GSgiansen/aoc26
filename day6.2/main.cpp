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
      //      std::cout << "reached for " << curr << std::endl;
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
std::string bfs_pp(const std::map<std::string, std::set<std::string>> &nodes,
                   std::string start_id, std::string end_id) {
  std::queue<std::pair<std::string, std::string>> q; // curr_id, path
  std::set<std::string> seen;
  q.push({start_id, start_id});
  seen.insert(start_id);
  while (!q.empty()) {
    auto [curr, steps] = q.front();
    q.pop();
    if (curr == end_id) {
      std::cout << "path taken from " << start_id << " to " << end_id << " is "
                << steps << std::endl;
      std::cout << "length of path is " << split(steps, ',').size() - 1
                << std::endl;
      return steps;
    }
    auto it = nodes.find(curr);
    if (it == nodes.end())
      continue;
    for (auto &nxt : it->second) {
      if (seen.insert(nxt).second)
        q.push({nxt, steps + "," + nxt});
    }
  }
}
std::map<std::string, int>
computeAllDistances(const std::string &start,
                    const std::map<std::string, std::set<std::string>> &nodes) {
  std::map<std::string, int> dist;
  std::queue<std::string> q;
  dist[start] = 0;
  q.push(start);
  while (!q.empty()) {
    std::string curr = q.front();
    q.pop();
    auto it = nodes.find(curr);
    if (it == nodes.end())
      continue;
    for (const auto &nxt : it->second) {
      if (dist.count(nxt) == 0) {
        dist[nxt] = dist[curr] + 1;
        q.push(nxt);
      }
    }
  }
  return dist;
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
  std::map<std::string, std::pair<int, int>> coordinates;
  coordinates["1"] = {47, 30};
  coordinates["2"] = {29, 59};
  coordinates["3"] = {56, 35};

  for (const auto &[id, adj] : nodes) {
    if (adj.size() == 2)
      corners.push_back(id);
  }
  std::cout << "length of side is " << side << std::endl;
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
  // bfs_pp(nodes, "1", "2");
  // bfs_pp(nodes, "1", "3");
  // bfs_pp(nodes, "2", "3");

  // bfs_pp(nodes, corners[0], corners[1]);
  bfs_pp(nodes, corners[1],
         corners[2]); // these are the same side, which means they must either
                      // be increment all x or y changes

  // construct relative coordinates without consiering he shift
  std::string C = corners[0];
  auto d1 = computeAllDistances(C, nodes);

  std::string Cx;
  for (const auto &c : corners)
    if (d1[c] == side - 1) {
      Cx = c;
      break;
    }

  auto d2 = computeAllDistances(Cx, nodes);

  std::map<std::string, std::pair<int, int>> local;
  for (const auto &[id, dist1] : d1) {
    int x = (dist1 - d2.at(id) + (side - 1)) / 2;
    int y = dist1 - x;
    local[id] = {x, y};
  }
  std::cout << "middle is " << *result.begin() << std::endl;
    // try every way of flipping / rotating the grid
  for (int swap = 0; swap < 2; swap++) {
    for (int sx : {1, -1}) {
      for (int sy : {1, -1}) {

        // apply this orientation to every light
        std::map<std::string, std::pair<int, int>> oriented;
        for (auto &[id, pos] : local) {
          int a = swap ? pos.second : pos.first;
          int b = swap ? pos.first : pos.second;
          oriented[id] = {sx * a, sy * b};
        }

        // light 1 tells us the shift
        int shift_x = coordinates["1"].first - oriented["1"].first;
        int shift_y = coordinates["1"].second - oriented["1"].second;

        // lights 2 and 3 must be tgt with their shift
        bool ok = true;
        for (std::string id : {"2", "3"}) {
          if (oriented[id].first + shift_x != coordinates[id].first)
            ok = false;
          if (oriented[id].second + shift_y != coordinates[id].second)
            ok = false;
        }
        if (!ok)
          continue;

        std::cout << "2026 is at " << oriented["2026"].first + shift_x << ","
                  << oriented["2026"].second + shift_y << std::endl;
      }
    }
  }
  return 0;
}
