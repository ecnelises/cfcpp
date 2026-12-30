/* cf-test
purpose = "A parenthesized forward declaration and its ordinary definition denote the same function."
clauses = ["temp.fct", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> T(f)(T x);
template<class T> T f(T x) { return x; }
int main() { return f(42); }
