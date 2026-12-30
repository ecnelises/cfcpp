/* cf-test
purpose = "Look past a parameter to an unscoped enum type."
clauses = ["dcl.fct.default", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct S {
  enum E { v = 42 };
  static int f(int E = E::v) { return E; }
};
int main() { return S::f(); }
