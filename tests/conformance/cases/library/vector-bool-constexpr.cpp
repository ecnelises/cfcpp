/* cf-test
purpose = "Erase, insert, flip and compact multiple words during constant evaluation."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
constexpr int f() {
  std::vector<bool> v;
  v.reserve(129);
  for (int i = 0; i < 129; ++i)
    v.push_back(i % 3 == 0);
  auto i = v.erase(v.begin() + 1, v.begin() + 4);
  i = v.insert(i, 3, false);
  v.flip();
  v.resize(64);
  v.shrink_to_fit();
  return !v[0] && v[1] && v[2] && !v[63] ? 42 : 1;
}
static_assert(f() == 42);
int main() { return f(); }
