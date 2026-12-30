/* cf-test
purpose = "Parentheses in the preceding decltype specifier still delimit its expression."
clauses = ["dcl.meaning", "dcl.type.decltype"]
mode = "run"
result = 42
*/
template<class T> decltype(sizeof(T))(f)(T a) { return a; }
int main() { return f(42); }
