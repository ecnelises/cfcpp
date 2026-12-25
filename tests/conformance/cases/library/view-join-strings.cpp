/* cf-test
purpose = "Iterate over a sequence of strings without inserting characters between rows."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string>
int main() {
  std::string words[]{"an", "", " ", "example"};
  std::string s;
  for (char c : words | std::views::join) s += c;
  return s == "an example" ? 42 : 1;
}
