/* cf-test
purpose = "A throwing value conversion restores the previous error through its nonthrowing move constructor."
clauses = ["expected.object.assign"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct X {
  int v;
  explicit X(int n) : v(n) {
    if (n == 0)
      throw 1;
  }
  X(const X &a) : v(a.v) {
    if (v == 0)
      throw 2;
  }
  X(X &&a) noexcept(false) : v(a.v) {}
  X &operator=(int n) {
    v = n;
    return *this;
  }
  X &operator=(const X &a) {
    v = a.v;
    return *this;
  }
};
int main() {
  std::expected<X, int> a(std::unexpect, 42);
  try {
    a = 0;
    return 1;
  } catch (int i) {
    return !a && i == 1 ? a.error() : 2;
  }
}
