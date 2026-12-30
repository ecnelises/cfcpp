/* cf-test
purpose = "Preserve object evaluation before passing a function by reference."
clauses = ["expr.ref", "dcl.init.ref"]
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
int g(int (&p)(int)) { return seen == 1 ? p(41) : 1; }
int main() { return g(get().f); }
