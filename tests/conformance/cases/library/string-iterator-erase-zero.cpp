/* cf-test
purpose = "An empty erasure at position zero selects the positional overload."
clauses = ["string.iterators", "string.erase"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto &same = s.erase(0, 0);
  return &same == &s && s == "abc" ? 42 : 1;
}
