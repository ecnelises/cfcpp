/* cf-test
purpose = "Deduce the target from an earlier argument despite an ambiguous overload set."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T> int g(T v, T (*p)(T)) { return p(v); }
int main() { return g(41, f); }
