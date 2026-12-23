/* cf-test
purpose = "Remove selected keys and count them during constant evaluation."
clauses = ["set.erasure"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
constexpr int f() {
  std::set<int> s{1, 20, 22, 3, 5};
  auto n = std::erase_if(s, [](int x) { return x % 2; });
  return n == 3 ? *s.begin() + *s.rbegin() : 0;
}
static_assert(f() == 42);
int main() { return f(); }
