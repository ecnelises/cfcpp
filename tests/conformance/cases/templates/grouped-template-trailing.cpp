/* cf-test
purpose = "A trailing return type can refer to a parameter after a parenthesized name."
clauses = ["dcl.meaning", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> auto(f)(T x) -> decltype(x + 2) { return x + 2; }
int main() { return f(40); }
