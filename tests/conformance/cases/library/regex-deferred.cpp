/* cf-test
purpose = "Retain a failed search state and commit a successful search through either allocator-aware move."
clauses = ["re.results.const", "re.results.state", "re.results.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  cmatch one, two;
  regex expr("([a-z]+)");
  if (!regex_search("12ab", one, expr))
    return 1;
  two = one;
  if (two != one)
    return 2;
  cmatch three(std::move(two));
  if (three != one)
    return 3;
  two = std::move(three);
  if (two != one)
    return 4;
  cmatch failed;
  regex_match("42", failed, expr);
  one = failed;
  return one.ready() && one.empty() && one == failed && one != two ? 42 : 5;
}
