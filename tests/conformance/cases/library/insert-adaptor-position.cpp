/* cf-test
purpose = "Retain the iterator returned by insertion when the vector reallocates"
clauses = ["inserter","insert.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
constexpr int f() {
  std::vector<int> v{0, 3};
  auto i = std::inserter(v, v.begin() + 1);
  const int t = 4;
  *i++ = t;
  *i++ = 2;
  return v.size() == 4 && v[0] == 0 && v[3] == 3 ? v[1] * 10 + v[2] : 0;
}
static_assert(f() == 42);
int main() { return f(); }
