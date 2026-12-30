/* cf-test
purpose = "Qualify through an outer class hidden by the parameter."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
struct E {
  enum X { v = 42 };
};
struct S {
  int f(int E = E::v) { return E; }
};
int main() { return S{}.f(); }
