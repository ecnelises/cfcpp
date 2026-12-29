/* cf-test
purpose = "Introduce a parameter type from a function template declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> void f(class S &, T);
S *q;
int main() { return q == nullptr ? 42 : 0; }
