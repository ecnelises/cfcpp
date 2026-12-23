/* cf-test
purpose = "Preserve the existing key after value initialization throws."
clauses = ["map.access","associative.reqmts.except"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
struct X {
  int n;
  X() : n(0) { throw 42; }
  X(int i) : n(i) {}
};
int main() {
  std::map<int, X> m;
  m.try_emplace(1, 42);
  try {
    m[2];
    return 1;
  } catch (int) {
  }
  return m.size() == 1 ? m[1].n : 1;
}
