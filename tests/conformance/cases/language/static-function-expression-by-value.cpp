/* cf-test
purpose = "Deduce a value parameter after function-to-pointer conversion."
clauses = ["temp.deduct.call", "conv.func"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) { return x + 1; }
};
template<class F> int call(F p) { return p(41); }
int main() { return call(A{}.f); }
