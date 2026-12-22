/* cf-test
purpose = "An exception while copying a value across alternatives restores the destination error."
clauses = ["expected.object.assign"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct X {
  int v;
  explicit X(int n) : v(n) {}
  X(const X &a) : v(a.v) { throw 2; }
  X(X &&a) noexcept(false) : v(a.v) {}
  X &operator=(const X &a) {
    v = a.v;
    return *this;
  }
};
int main() {
  std::expected<X, int> a(std::unexpect, 42), b(std::in_place, 1);
  try {
    a = b;
    return 1;
  } catch (int i) {
    return !a && i == 2 ? a.error() : 2;
  }
}
