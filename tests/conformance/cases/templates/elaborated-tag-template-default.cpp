/* cf-test
purpose = "Introduce a tag in a default type argument."
clauses = ["dcl.type.elab", "temp.param"]
mode = "run"
result = 42
*/
template<class T = class S> struct X {};
S *q;
int main() { return q ? 1 : 42; }
