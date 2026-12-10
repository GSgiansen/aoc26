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
void print_mat(std::vector<std::vector<std::string>> mat) {
  for (int i = 0; i < mat.size(); i++) {
    for (int j = 0; j < mat[0].size(); j++) {
      std::cout << mat[i][j] << " ";
    }
    std::cout << "\n";
  }
}

int base_cost(char c) {
  switch (c) {
  case '|':
    return 2;
  case '-':
    return 3;
  case 'F':
    return 5;
  case '7':
    return 7;
  case 'L':
    return 11;
  case 'J':
    return 13;
  }
  return 0;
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
  std::vector<std::string> matrix;
  while (std::getline(file, line)) {
    matrix.push_back(line);
  }
  int m = matrix.size();
  int n = matrix[0].size();
  std::string all_chars = "|-F7LJ";
  // each grid that is . will be all the possible states
  std::vector<std::vector<std::string>> poss_grid(m,
                                                  std::vector<std::string>(n));
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      if (matrix[i][j] != '.')
        poss_grid[i][j] = matrix[i][j];
      else {
        poss_grid[i][j] = (all_chars);
      }
    }
  }
  std::cout << " Input is " << std::endl;
  print_mat(poss_grid);
  bool changed = true;
  std::vector<std::pair<int, int>> dirs = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
  while (changed) {
    auto before = poss_grid;
    for (int i = 0; i < m; i++) {
      for (int j = 0; j < n; j++) {
        auto &me = poss_grid[i][j];
        if (i == 0) {
          me.erase(std::remove(me.begin(), me.end(), '|'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'L'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'J'), me.end());
        }
        if (i == m - 1) {
          me.erase(std::remove(me.begin(), me.end(), '|'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'F'), me.end());
          me.erase(std::remove(me.begin(), me.end(), '7'), me.end());
        }
        if (j == 0) {
          me.erase(std::remove(me.begin(), me.end(), '-'), me.end());
          me.erase(std::remove(me.begin(), me.end(), '7'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'J'), me.end());
        }
        if (j == n - 1) {
          me.erase(std::remove(me.begin(), me.end(), '-'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'F'), me.end());
          me.erase(std::remove(me.begin(), me.end(), 'L'), me.end());
        }
        if (me == "#") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            }
          }
        }
        if (me == "F") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            }
          }
        }
        if (me == "7") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            }
          }
        }
        if (me == "L") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            }
          }
        }
        if (me == "J") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            }
          }
        }
        if (me == "|") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '-'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            }
          }
        }
        if (me == "-") {
          for (auto [x, y] : dirs) {
            int dx = i + x;
            int dy = j + y;
            if (dx < 0 or dx >= m or dy < 0 or dy >= n)
              continue;
            auto &cell = poss_grid[dx][dy];
            if (x == 0 and y == 1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
            } else if (x == 0 and y == -1) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            } else if (x == -1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'F'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), '7'),
                         cell.end());
            } else if (x == 1 and y == 0) {
              cell.erase(std::remove(cell.begin(), cell.end(), '|'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'L'),
                         cell.end());
              cell.erase(std::remove(cell.begin(), cell.end(), 'J'),
                         cell.end());
            }
          }
        }
      }
    }
    changed = before != poss_grid;
  }

  long long total = 0;
  for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++)
      if (poss_grid[i][j].size() == 1 && poss_grid[i][j][0] != '#')
        total += base_cost(poss_grid[i][j][0]) * (1LL + i + 1000LL * j);

  std::cout << " Output is " << std::endl;
  print_mat(poss_grid);
  std::cout << "TOtal cost is " << total << std::endl;

  return 0;
}
