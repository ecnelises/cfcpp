/* cf-test
purpose = "Defaulting the constructor on its first declaration preserves value-initialization zeroing."
clauses = ["dcl.fct.def.default", "dcl.init"]
mode = "run"
result = 42
*/
struct X { int n; X() = default; };
int main() { X x{}; return 42 + x.n; }
