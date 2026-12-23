/* cf-test
purpose = "Compare a bounded substring against a counted pointer, a view and an owning string."
clauses = ["string.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abcdef";
  return s.compare(2, 2, "cd") == 0 && s.compare(0, 2, "abx", 2) == 0 &&
                 s.compare(0, 2, std::string_view("!ab"), 1, 2) == 0 &&
                 s.compare(1, 2, s, 1, 2) == 0
             ? 42
             : 1;
}
