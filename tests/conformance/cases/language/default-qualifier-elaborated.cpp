/* cf-test
purpose = "Compare ordinary function defaults with elaborated parameter types."
clauses = ["dcl.fct.default", "dcl.type.elab"]
mode = "run"
result = 42
*/
enum class E { v = 42 };
int f(enum E E = E::v) { return int(E); }
int main() { return f(); }
