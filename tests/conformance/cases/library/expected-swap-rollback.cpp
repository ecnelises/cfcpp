/* cf-test
purpose = "If moving the value throws, the nonthrowing error move restores the original failed object."
clauses = ["expected.object.swap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct X {
  int v;
  X(int n) : v(n) {}
  X(X &&a) noexcept(false) : v(a.v) { throw 42; }
  X &operator=(X &&a) {
    v = a.v;
    return *this;
  }
};
int main() {
  std::expected<X, int> a(std::in_place, 20), b(std::unexpect, 22);
  try {
    a.swap(b);
    return 1;
  } catch (int i) {
    if (i != 42 || !a || b)
      return 2;
    return a->v + b.error();
  }
}
