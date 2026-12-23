/* cf-test
purpose = "Rehash a map during constant evaluation using a constexpr hash function."
clauses = ["unord.map.modifiers","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <unordered_map>
struct H {
  constexpr std::size_t operator()(int k) const { return k; }
};
constexpr int f() {
  std::unordered_map<int, int, H> m;
  m.try_emplace(1, 20);
  m[2] = 22;
  m.rehash(9);
  return m.at(1) + m.at(2);
}
static_assert(f() == 42);
int main() { return f(); }
