/* cf-test
purpose = "A function pointer alias template can first declare a class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> using F = void (*)(class S &, T);
S *q;
int main() { return q == nullptr ? 42 : 0; }
