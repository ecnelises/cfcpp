/* cf-test
purpose = "Swap two proxies and each ordering of a proxy and bool lvalue."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v{1, 0};
  auto x = v[0];
  auto y = v[1];
  swap(x, y);
  if (x || !y)
    return 1;
  bool b = false;
  swap(b, y);
  if (!b || y)
    return 2;
  swap(v[0], b);
  return x && !y && !b ? 42 : 3;
}
