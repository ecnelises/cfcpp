/* cf-test
purpose = "Distinguish the enum tag from both a field and a parameter."
clauses = ["dcl.fct.default", "dcl.enum"]
mode = "run"
result = 42
*/
struct S {
  enum E { v = 42 } E;
  int f(int E = E::v) { return E; }
};
int main() { return S{}.f(); }
