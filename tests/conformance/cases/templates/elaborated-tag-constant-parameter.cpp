/* cf-test
purpose = "A pointer template parameter can introduce the pointee class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<struct S *P> struct X {};
S *p;
int main() { return p ? 1 : 42; }
