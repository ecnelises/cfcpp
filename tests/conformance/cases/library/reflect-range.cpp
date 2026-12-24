/* cf-test
purpose = "Iterate a dynamic range of types in constant evaluation"
clauses = ["expr.const.reflect", "stmt.ranged"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <vector>
consteval int f() {
  std::vector<info> v{^^int, ^^short};
  int n = 0;
  for (auto r : v) {
    n += size_of(r);
  }
  return n * 7;
}
int main() { return f(); }
