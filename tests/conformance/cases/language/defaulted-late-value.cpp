/* cf-test
purpose = "A value-initialized class still uses a default member initializer in a later defaulted constructor."
clauses = ["dcl.fct.def.default", "dcl.init"]
mode = "run"
result = 42
*/
struct Late { int n = 42; Late(); };
Late::Late() = default;
int main() { Late a{}; return a.n; }
