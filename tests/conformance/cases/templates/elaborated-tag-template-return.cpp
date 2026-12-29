/* cf-test
purpose = "Recognize an elaborated result type before a function declarator."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct S *f(T);
S *q;
int main() { return q ? 1 : 42; }
