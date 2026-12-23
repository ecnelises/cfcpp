/* cf-test
purpose = "Format associative entries with separate key and value punctuation."
clauses = ["format.range.fmtmap"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <map>
int main() {
  std::map<int, int> m{{1, 2}, {3, 4}};
  return std::format("{}", m) == "{1: 2, 3: 4}" ? 42 : 1;
}
