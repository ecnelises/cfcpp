/* cf-test
purpose = "Find the type declared later in a complete-class context."
clauses = ["dcl.fct.default", "class.mem"]
mode = "run"
result = 42
*/
struct S {
  int f(int E = E::v) { return E; }
  enum class E1 { v = 42 };
  struct E {
    enum { v = 42 };
  };
};
int main() { return S{}.f(); }
