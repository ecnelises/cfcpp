/* cf-test
purpose = "Do not evaluate the receiver in noexcept but account for its potentially throwing call."
clauses = ["expr.ref", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}

int main() {
  static_assert(!noexcept(get().f));
  return seen == 0 ? 42 : 1;
}
