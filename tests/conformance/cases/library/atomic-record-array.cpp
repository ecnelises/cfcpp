/* cf-test
purpose = "Padding comparisons descend through bases and nested arrays."
clauses = ["atomics.ref.ops", "class.derived"]
mode = "run"
result = 42
*/
#include <atomic>
struct Base {
  short key;
};
struct Entry : Base {
  int value;
};
struct Matrix {
  Entry x[4][5];
};
int main() {
  Matrix a{};
  a.x[2][4].key = 1;
  std::atomic_ref<Matrix> m(a);
  Matrix b{}, c{};
  c.x[3][3].value = 42;
  if (m.compare_exchange_strong(b, c) || b.x[2][4].key != 1)
    return 1;
  if (!m.compare_exchange_strong(b, c))
    return 2;
  return m.load().x[3][3].value;
}
