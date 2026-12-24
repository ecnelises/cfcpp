/* cf-test
purpose = "Copy from a const xvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct T {
  int n;
  T() = default;
  T(T &&t) : n(5) {}
  T(const T &t) : n(42) {}
};
int main() {
  const T t{};
  return auto(static_cast<const T &&>(t)).n;
}
