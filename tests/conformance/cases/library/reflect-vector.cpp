/* cf-test
purpose = "Grow a vector of reflection values in constant evaluation"
clauses = ["expr.const.reflect", "vector"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <vector>
consteval int f() {
  std::vector<info> v;
  v.push_back(^^int);
  v.push_back(^^char);
  return size_of(v[0]) * 10 + v.size();
}
int main() { return f(); }
