/* cf-test
purpose = "Deduce a function pointer return from a static member named on a temporary."
clauses = ["dcl.spec.auto", "conv.func"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
auto make() { return A{}.f; }
int main() { return make()(41); }
