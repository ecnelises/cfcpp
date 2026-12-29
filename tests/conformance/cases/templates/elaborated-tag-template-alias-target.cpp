/* cf-test
purpose = "A template alias may introduce a bare class as its target."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> using P = class S;
S *q;
int main() { return q ? 1 : 42; }
