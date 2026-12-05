#include <algorithm>
#include <cstdlib>
#include <format>
#include <fstream>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
std::vector<std::string> splitWhitespace(const std::string &str) {
  std::istringstream iss(str);
  std::vector<std::string> tokens;
  std::string word;

  while (iss >> word) {
    tokens.push_back(word);
  }

  return tokens;
}

// takes in a button and returns an operation to do
std::vector<std::string> splitButton(const std::string &str) {
  std::string curr = "";
  std::vector<std::string> operations;

  std::cout << "str is now " << str << std::endl;

  if (str == "bksp")
    return {"bksp"};
  if (str == "oct")
    return {"oct"};
  for (char c : str) {
    if (c == '\0') {
      std::cout << "encountered a null char" << std::endl;
      continue;
    }
    if (std::isdigit(c))
      curr += c;
    else {
      if (!curr.empty())
        operations.push_back(curr);
      operations.push_back(std::string(1, c));
      curr = "";
    }
  }
  if (!curr.empty())
    operations.push_back(curr);

  // remove white space
  for (std::string &s : operations) {
    s.erase(std::remove_if(s.begin(), s.end(),
                           [](unsigned char c) { return std::isspace(c); }),
            s.end());
  }
  return operations;
}
int correctOverflow(int curr, int prev) {
  if (curr >= 10000) return prev;
  return curr;
}
// takes in an operation applies it to the current number
int processOperation(std::vector<std::string> operation, int curr) {
  for (auto &c : operation) std::cout << "operation with " << c << std::endl;

  if (operation.size() == 1 && std::isdigit(operation[0][0]))
    return correctOverflow(curr * 10 + std::stoi(operation[0]), curr);
  if (operation[0] == "bksp")
    return correctOverflow(curr / 10, curr);
  if (operation[0] == "oct") {
    // return std::stoi(std::format("{:o}", curr));
    std::stringstream ss;
    ss << std::oct << curr;
    std::string octalStr = ss.str();

    return correctOverflow(std::stoi(octalStr), curr);
  }
  if (operation[0] == "/")
    return correctOverflow(curr / (std::stoi(operation[1])), curr);
  if (operation[0] == "*")
    return correctOverflow(curr * (std::stoi(operation[1])), curr);
  if (operation[1] == "-" and operation[2] == ">") {
    // l;axe to do maht sop do string manipulation
    std::string text = std::to_string(curr);

    std::replace(text.begin(), text.end(), operation[0][0], operation[3][0]);

    return correctOverflow(std::stoi(text), curr);
  }
  std::cout << " nebver hit here" << std::endl;
  return 0;
}

int backtrack(std::vector<std::vector<std::string>> operations, int curr, std::set<int>& seen) {
  if (curr >= 10000) return curr;
  if (!seen.insert(curr).second) return 0;
  // we take the current index dont take it
  int prev = curr;

  for (int i = 0; i < operations.size(); i++) {      
    int applied = processOperation(operations[i], curr);
    backtrack(operations, applied, seen);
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

  std::getline(file, line);

  int ans = 0;
  std::vector<std::string> buttons = splitWhitespace(line);
  std::cout << "first button is " << buttons[1] << std::endl;
  std::vector<std::vector<std::string>> operations;
  for (auto &button : buttons) {
    std::vector<std::string> operation =
        splitButton(button.substr(1, button.size() - 2));
    // for (auto& op : operations) {
    // std::cout << "op is " << op << std::endl;
    //}
    operations.push_back(operation);
  }
  std::set<int> seen;
  backtrack(operations, 0, seen);

  for (auto& i: seen) ans += i;
  std::cout << "ans is " << ans << std::endl;
  return 0;
}
