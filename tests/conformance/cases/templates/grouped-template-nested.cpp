/* cf-test
purpose = "Multiple redundant parentheses preserve the function name."
clauses = ["dcl.meaning", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> int(((f)))(T x) { return x; }
int main() { return f(42); }
