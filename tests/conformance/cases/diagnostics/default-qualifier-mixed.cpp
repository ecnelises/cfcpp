/* cf-test
purpose = "Diagnose the later evaluated parameter in a qualified expression."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  enum E { v = 42 };
  int f(int E = E::v + E) { return E; } // cf-fail
};
int main() { return S{}.f(); }
