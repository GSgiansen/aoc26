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


  file.close();
  std::string order = "roygbv";
  int ans = 0;
  int i = 0;
  std::cout << "n is " << n << "i is " << i  << std::endl;
  std::cout << "line is " << line << std::endl;
  int curr_ptr = 0;



  while (i < n) {
    // i is just the idnex across the programme
    int c = order.find(line[i]);
    int pos_diff = (c - curr_ptr + 6 ) % 6;
    std::cout << "diff is pos_diff " << pos_diff << std::endl;
    if (pos_diff == 0)
      ans += 6;
    else
      ans += pos_diff;
    i++;
    curr_ptr = c; 
  }

  std::cout << "moved total of " << ans << std::endl;
  return 0;
}
