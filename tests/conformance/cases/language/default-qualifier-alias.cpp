/* cf-test
purpose = "Use a type alias hidden by a parameter."
clauses = ["dcl.fct.default", "dcl.typedef"]
mode = "run"
result = 42
*/
struct S {
  struct C {
    enum { v = 42 };
  };
  using E = C;
  int f(int E = E::v) { return E; }
};
int main() { return S{}.f(); }
