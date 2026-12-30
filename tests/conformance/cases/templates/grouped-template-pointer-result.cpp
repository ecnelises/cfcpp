/* cf-test
purpose = "Parentheses around the function name inside a pointer return declarator do not turn it into a variable."
clauses = ["dcl.meaning", "dcl.ptr"]
mode = "run"
result = 42
*/
int f(int x) { return x; }
template<class T> T (*(g)(T))(T) { return &f; }
int main() { return g(0)(42); }
