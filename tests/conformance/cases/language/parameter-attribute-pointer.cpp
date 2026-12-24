/* cf-test
purpose = "Deduce a function pointer with a named attributed declarator."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
template <class T> int f(int (*p [[maybe_unused]])(T), T n) { return p(n); }
int get(int k) { return k; }
int main() { return f(get, 42); }
