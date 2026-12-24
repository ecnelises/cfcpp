/* cf-test
purpose = "Prefer the matching non-const copy constructor."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct T {
  int n;
  T() = default;
  explicit T(T &t) : n(t.n + 2) {}
  T(const T &t) : n(t.n + 1) {}
};
int main() {
  T t;
  t.n = 40;
  return auto(t).n;
}
