/* cf-test
purpose = "Remove selected entries and count them during constant evaluation."
clauses = ["map.erasure"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
constexpr int f() {
  std::map<int, int> m{{1, 20}, {2, 22}, {3, 3}};
  auto n = std::erase_if(m, [](auto &p) { return p.first == 3; });
  return n ? m.at(1) + m.at(2) : 0;
}
static_assert(f() == 42);
int main() { return f(); }
