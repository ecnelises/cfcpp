/* cf-test
purpose = "Both transform operations initialize nonmovable prvalue results directly in the target union."
clauses = ["expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct X {
  int n;
  X(int v) : n(v) {}
  X(const X &) = delete;
  X(X &&) = delete;
};
int main() {
  std::expected<int, int> a(23), b(std::unexpect, 19);
  auto x = a.transform([](int n) { return X(n); });
  auto y = b.transform_error([](int n) { return X(n); });
  return x->n + y.error().n;
}
