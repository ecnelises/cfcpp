/* cf-test
purpose = "Every array element runs its out-of-class defaulted constructor."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
int count;
struct X { int n = ++count; X(); };
X::X() = default;
int main() { X values[2]; return 40 * values[0].n + values[1].n; }
