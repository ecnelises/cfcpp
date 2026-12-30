/* cf-test
purpose = "Use the image of a static constexpr aggregate at block scope."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
int main() {
  static constexpr R r{42};
  static_assert(r.n == 42);
  return r.n;
}
