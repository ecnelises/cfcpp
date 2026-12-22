/* cf-test
purpose = "Move-only elements can be exchanged without a user-defined swap function"
clauses = ["concept.swappable","concept.moveconstructible"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct M {
  int i;
  M(int v) : i(v) {}
  M(M &&m) noexcept : i(m.i) { m.i = 0; }
  M &operator=(M &&m) noexcept {
    i = m.i;
    m.i = 0;
    return *this;
  }
};
int main() {
  M x(7), y(42);
  std::ranges::swap(x, y);
  return x.i;
}
