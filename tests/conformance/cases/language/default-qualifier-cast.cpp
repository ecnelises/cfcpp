/* cf-test
purpose = "Use the elaborated enum type in a cast."
clauses = ["dcl.fct.default", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = static_cast<enum E>(E::v)) : E(E) {}
};
int main() { return int(S{}.E); }
