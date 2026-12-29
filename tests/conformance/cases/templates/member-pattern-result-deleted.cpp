/* cf-test
purpose = "Permit a deleted template with incomplete result type."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct S f(T) = delete;
S *q;
int main() { return q ? 1 : 42; }
