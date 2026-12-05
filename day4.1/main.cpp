#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

bool check_substr(std::string full_seq, std::string &sub_seq) {
  // brute throgh and see the sub_seq ca form thje full_seq
  int remainder = 0;
  int multiples = 0;
  std::cout << "parsed in " << full_seq << " and " << sub_seq << std::endl;
  if (full_seq.size() % sub_seq.size() == 0)
    multiples = full_seq.size() / sub_seq.size();
  else {
    multiples = full_seq.size() / sub_seq.size();
    remainder = full_seq.size() - multiples * sub_seq.size();
  }
  if (multiples == 0)
    return false;
  // checking that the sub_seq does match with the full_seq before the remainder
  for (int i = 0; i < multiples * sub_seq.size(); i++) {
    size_t slot = i % sub_seq.size();
    char wanted = full_seq[i];

    if (wanted == '?')
      continue;
    if (sub_seq[slot] == '?') {
      sub_seq[slot] = wanted;
    } else if (sub_seq[slot] != wanted) {
      return false;
    }
  }

  // keep track of the cfmed chars, adjust the sub_seq as such
  //

  if (remainder == 0)
    return true;

  // means just check the end
  for (int i = multiples * sub_seq.size(); i < full_seq.size(); i++) {
    if ((full_seq[i] != sub_seq[i - multiples * sub_seq.size()]) &&
        full_seq[i] != '?' && sub_seq[i - multiples * sub_seq.size()] != '?') {
      // std::cout << "stirng for full_seq is " << full_seq[i] << std::endl;
      // std::cout << "string for sub_seq is "
      //          << sub_seq[i - multiples * sub_seq.size()] << std::endl;
      // std::cout << "failurer at " << i << " " << i - multiples *
      // sub_seq.size()
      //          << std::endl;
      return false;
    }
  }

  std::cout << "valid with " << sub_seq << std::endl;
  return true;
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
  int ans = 0;

  for (auto &l : matrix) {
    // iterate across the line by line now
    int current_size = l.size();
    int smallest = l.size();
    for (int i = current_size; i > 0; i--) {
      // std::cout << "\n checking for " << i << std::endl;
      std::string candidate = l.substr(0, i);
      if (check_substr(l, candidate)) {
        // valid substring we can use
        std::cout << "here with " << i << std::endl;
        smallest = i;
      }
    }
    std::cout << "smallest valid is " << smallest << std::endl;
    ans += smallest;
  }
  std::cout << "ans is " << ans << std::endl;

  return 0;
}
