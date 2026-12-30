/* cf-test
purpose = "Deduce the target from an argument following an ambiguous overload set."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T> int g(T (*p)(T), T v) { return p(v); }
int main() { return g(f, 41); }
