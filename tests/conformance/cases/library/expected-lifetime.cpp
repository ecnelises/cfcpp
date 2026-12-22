/* cf-test
purpose = "Only the active nontrivial alternative is copied, moved, assigned and eventually destroyed."
clauses = ["expected.object.assign","expected.object.dtor","expected.object.swap","expected.object.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int live = 0;
struct X {
  int v;
  explicit X(int n) noexcept : v(n) { ++live; }
  X(const X &a) noexcept : v(a.v) { ++live; }
  X(X &&a) noexcept : v(a.v) {
    a.v = 0;
    ++live;
  }
  X &operator=(const X &a) {
    v = a.v;
    return *this;
  }
  X &operator=(X &&a) noexcept {
    v = a.v;
    a.v = 0;
    return *this;
  }
  ~X() { --live; }
};
int main() {
  {
    std::expected<X, X> a(std::in_place, 20), b(std::unexpect, 22);
    if (live != 2)
      return 1;
    auto c = a;
    auto d = std::move(b);
    if (live != 4 || c->v != 20 || d.error().v != 22)
      return 2;
    c = d;
    d = std::move(a);
    if (live != 4 || c.error().v + d->v != 42)
      return 3;
    c.emplace(6);
    if (live != 4)
      return 4;
    c.swap(b);
    if (live != 4 || b->v != 6 || c.error().v != 0)
      return 5;
  }
  return 42 + live;
}
