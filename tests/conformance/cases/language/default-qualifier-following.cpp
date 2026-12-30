/* cf-test
purpose = "Use the hidden enum name in a following parameter default."
clauses = ["dcl.fct.default", "basic.scope.param"]
mode = "run"
result = 42
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = E::v, enum E value = E::v) : E(value) {}
};
int main() { return int(S{}.E); }
