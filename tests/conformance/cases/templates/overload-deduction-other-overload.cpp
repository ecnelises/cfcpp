/* cf-test
purpose = "Deduce the target of an ambiguous set from a second set."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
int h(int x) { return 1; }
int h(char);
template<class T> int g(T (*p)(T), T (*q)(T)) { return p(40) + q(1); }
int main() { return g(f, h); }
