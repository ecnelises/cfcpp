/* cf-test
purpose = "A zero position selects the count insertion overload and returns the original string."
clauses = ["string.iterators", "string.insert"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "z";
  std::size_t n = 3;
  auto &same = s.insert(0, n, ' ');
  return &same == &s && s == "   z" ? 42 : 1;
}
