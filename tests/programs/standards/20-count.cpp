#include <string>
#include <unordered_map>
#include <vector>
int main() {
  const std::vector<std::string> words{"x", "xy", "x"};
  std::unordered_map<std::string, int> counts;
  for (const auto &word : words)
    ++counts[word];
  return 20 * counts.at("x") + 2 * counts.at("xy");
}
