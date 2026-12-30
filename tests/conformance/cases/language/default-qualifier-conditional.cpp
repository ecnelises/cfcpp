/* cf-test
purpose = "Use two qualified enumerators in the condition and result."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = E::v == E::v ? E::v : E::v) : E(E) {}
};
int main() { return int(S{}.E); }
