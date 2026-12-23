/* cf-test
purpose = "Verify singleton identity and the prescribed error category names."
clauses = ["syserr.errcat.objects"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  auto &g = std::generic_category();
  auto &s = std::system_category();
  return &g == &std::generic_category() && g != s &&
                 std::string(g.name()) == "generic" &&
                 std::string(s.name()) == "system"
             ? 42
             : 1;
}
