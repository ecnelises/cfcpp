/* cf-test
purpose = "Resolve the qualified enumerator inside parentheses."
clauses = ["dcl.fct.default", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = (E::v)) : E(E) {}
};
int main() { return int(S{}.E); }
