/* cf-test
purpose = "Sequence the object expression before the called function executes."
clauses = ["expr.ref", "expr.call"]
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
int main() { return g(get().f); }
