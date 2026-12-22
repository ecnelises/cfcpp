/* cf-test
purpose = "A throwing error conversion leaves the original value alive when the error has a nonthrowing move."
clauses = ["expected.object.assign"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int live = 0;
struct Value {
  int n;
  explicit Value(int i) noexcept : n(i) { ++live; }
  Value(Value &&a) noexcept : n(a.n) {
    ++live;
    a.n = 0;
  }
  Value &operator=(Value &&) = default;
  ~Value() { --live; }
};
struct Error {
  int n;
  explicit Error(int i) : n(i) {
    if (i == 0)
      throw 42;
  }
  Error(Error &&o) noexcept : n(o.n) {}
  Error &operator=(int i) {
    n = i;
    return *this;
  }
};
int main() {
  std::expected<Value, Error> x(std::in_place, 42);
  try {
    x = std::unexpected(0);
    return 1;
  } catch (int n) {
    if (!x || live != 1 || x->n != 42)
      return 2;
  }
  x = std::unexpected(42);
  return live == 0 ? x.error().n : 3;
}
