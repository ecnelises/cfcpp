/* cf-test
purpose = "Evaluate the receiver in a cast to a function pointer."
clauses = ["expr.ref", "expr.static.cast"]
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
int g(int (*p)(int)) { return seen == 1 ? p(41) : 1; }
int main() { return g(static_cast<int (*)(int)>(get().f)); }
