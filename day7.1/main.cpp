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
  std::map<std::string, std::pair<int, int>> coords;
  std::map<std::string, std::vector<std::string>> adjlst; // from_id: [to_id]
  std::map<std::string, int> indeg;
  std::map<std::string, std::pair<std::string, std::pair<int, int>>>
      edges; // {id: <node_from, <increment_x, increment_y>>
  std::map<std::string, std::pair<std::string, std::string>> betweens;

  while (std::getline(file, line)) {
    auto broken_line = split(line, ' ');
    if (broken_line.size() == 4) {
      // case 1
      std::string id = broken_line[0];
      auto coord_s = split(broken_line[3], ',');

      coords[id] = {std::stoi(coord_s[0]), std::stoi(coord_s[1])};

    } else if (broken_line.size() == 5) {
      // case 2
      // edge will contain the transform
      std::string id1 = broken_line[0];
      std::string id2 = broken_line[4];
      indeg[id1]++;
      if (!indeg[id2])
        indeg[id2] = 0;
      auto coord_s = split(broken_line[2], ',');
      // to get to id2, i need id1 + the transform
      edges[id1] = {id2, {std::stoi(coord_s[0]), std::stoi(coord_s[1])}};
      adjlst[id2].push_back(id1);
    } else {
      // case 3
      // edge will contain the transform and need to have both edges done
      std::string id1 = broken_line[0];
      std::string id2 = broken_line[3];
      std::string id3 = broken_line[5];
      if (!indeg[id2])
        indeg[id2] = 0;
      if (!indeg[id3])
        indeg[id3] = 0;

      betweens[id1] = {id2, id3};
      adjlst[id3].push_back(id1);
      adjlst[id2].push_back(id1);
      indeg[id1] += 2;

      continue;
    }
  }
  // break into the few different statements that we can compute with
  // between means halfway
  // 1. id is at
  // 2. id is <x, y> from id2
  // 3. id is between id1 and id2
  //
  // do a topological sort from the ones with no innodes (case 1.)
  for (const auto &i : indeg) {
    std::cout << "id of " << i.first << " has indegree of " << i.second
              << std::endl;
  }
  for (const auto &c : edges) {
    std::cout << "edge of " << c.first << ": " << c.second.first << " ("
              << c.second.second.first << ", " << c.second.second.second << ")"
              << std::endl;
  }
  for (const auto &b : betweens) {
    std::cout << "betweens with " << b.first << ": " << b.second.first << ", "
              << b.second.second << std::endl;
  }

  std::queue<std::string> q;
  // (count, "id")
  for (auto &[c, in] : indeg) {
    if (in == 0)
      q.push(c);
  }

  while (!q.empty()) {
    auto curr = q.front();
    std::cout << "curr is " << curr << std::endl;
    q.pop();

    for (auto &nxt : adjlst[curr]) {
      std::cout << "nxt is " << nxt << std::endl;
      indeg[nxt] -= 1;
      if (indeg[nxt] == 0) {
        // std::cout << "performing case 2 for " << nxt << std::endl;
        if (edges.count(nxt)) {
          std::cout << "performing case 2 for " << nxt << std::endl;
          // means that it was from an edge and can be resolved
          auto &pp = edges[nxt];
          coords[nxt] = {coords[pp.first].first + pp.second.first, coords[pp.first].second +pp.second.second};
        } else if (betweens.count(nxt)) {

          auto &bet = betweens[nxt];
std::cout << "performing case 3 for " << nxt << "(" << bet.first << "," << bet.second << ")" << std::endl;
auto [x1, y1] = coords[bet.first];
auto [x2, y2] = coords[bet.second];
std::cout << "Midpoint: (" << (x1 + x2) / 2.0 << ", " << (y1 + y2) / 2.0 << ")" << std::endl;

          coords[nxt] = {(x1 + x2) /2 , (y1 + y2) / 2};

        }
        q.push(nxt);
      }
    }
  }
  for (const auto &[x, y] : coords) {
    std::cout << "(" << x << ", " << y.first << ", " << y.second << ")"
              << std::endl;
  }
  auto pos = coords["SHOVEL"];
  std::cout << "shovel is located at (" << pos.first << ", " << pos.second
            << ")" << std::endl;

  return 0;
}
