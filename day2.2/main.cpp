#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <cstdlib>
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
  int n;

  std::getline(file, line);
  n = line.size();


  // make a frequency map
  std::unordered_map<char, int> freq;

  for (char c: line) {
    freq[c] += 1;
  }


  file.close();
  std::string order = "roygbv";
  int ans = 0;
  int i = 0;
  int curr = 0;

  while (i < n) {
    // i is just the idnex across the programme
    int best_jump = 0;
    int best_dist = 0;
    for (auto& p : freq) {
      char c = p.first;
      int count = p.second;
      int nxt = order.find(c);
      int point_diff = (nxt - curr + 6) % 6;
      if (point_diff == 0) point_diff = 6;
      if (best_dist < point_diff) {
        best_dist = point_diff;
        best_jump = nxt;
      }
    }

    char c2 = order[best_jump];
    freq[c2]--;
    if (freq[c2] == 0) freq.erase(c2);
    ans += best_dist;
    std::cout << "ans is now " << ans << std::endl;
    curr = best_jump;
    i++;
  }

  std::cout << "moved total of " << ans << std::endl;
  return 0;
}
