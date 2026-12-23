/* cf-test
purpose = "Roll back an unsuccessful mapped construction."
clauses = ["associative.reqmts.except","map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
struct X {
  int n;
  X(int i) : n(i) {
    if (i < 0)
      throw 1;
  }
};
int main() {
  std::map<int, X> m;
  m.try_emplace(1, 42);
  try {
    m.try_emplace(2, -1);
    return 1;
  } catch (int) {
  }
  return m.size() == 1 ? m.at(1).n : 1;
}
