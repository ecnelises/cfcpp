/* cf-test
purpose = "Deduce a callback from an explicitly addressed overload set."
clauses = ["temp.deduct.call", "over.over"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(&f); }
