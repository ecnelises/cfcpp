/* cf-test
purpose = "Match a variadic callback signature against the set."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
int f(int x, ...) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T, ...)) { return p(41); }
int main() { return g(f); }
