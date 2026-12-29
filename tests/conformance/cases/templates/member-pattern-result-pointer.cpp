/* cf-test
purpose = "Permit an incomplete class behind a pointer."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct S *f(T x) { return nullptr; }
S *q;
int main() { return f(1) == q ? 42 : 1; }
