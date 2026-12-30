/* cf-test
purpose = "Use a scoped enum name hidden by the parameter in a member function."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
struct S {
  enum class E { v = 42 };
  int f(E E = E::v) { return int(E); }
};
int main() { return S{}.f(); }
