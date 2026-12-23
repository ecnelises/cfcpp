/* cf-test
purpose = "Combine iterator replacement, repetition and a self-referential substring replacement."
clauses = ["string.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "xxxx";
  s.replace(s.begin(), s.begin() + 2, "abc");
  s.replace(1, 1, 3, '#');
  s.replace(2, 1, s, 4, 2);
  return s == "a#cx#cxx" ? 42 : 1;
}
