/* cf-test
purpose = "Preserve existing elements if mapped construction throws."
clauses = ["unord.req.except","unord.map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
struct X {
  int n;
  X(int x) : n(x) {
    if (x < 0)
      throw 1;
  }
};
int main() {
  std::unordered_map<int, X> m;
  m.try_emplace(1, 42);
  try {
    m.try_emplace(2, -1);
    return 1;
  } catch (int) {
  }
  return m.size() == 1 ? m.at(1).n : 1;
}
