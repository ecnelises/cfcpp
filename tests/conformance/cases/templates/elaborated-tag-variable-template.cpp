/* cf-test
purpose = "Introduce a class from the declared type of a variable template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct S *p = nullptr;
S *q;
int main() { return p<int> == q ? 42 : 0; }
