/* cf-test
purpose = "Evaluate the receiver before passing an explicitly qualified base callback."
clauses = ["expr.ref", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  static int f(int n) { return n + 1; }
};
struct A : Base {};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}
int g(int (*p)(int)) { return seen == 1 ? p(41) : 1; }
int main() { return g(get().Base::f); }
