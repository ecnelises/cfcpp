/* cf-test
purpose = "Read a bit pattern in reverse order using reverse iterators."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v{1, 0, 1, 0, 0, 1};
  int s = 0;
  for (auto i = v.rbegin(); i != v.rend(); ++i)
    s = s * 2 + *i;
  return s == 37 ? 42 : s;
}
