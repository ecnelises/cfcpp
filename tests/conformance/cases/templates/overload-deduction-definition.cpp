/* cf-test
purpose = "Resolve a non-dependent set at its template definition."
clauses = ["temp.deduct.call", "temp.res"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
template<class U> int use(U) { return g(f); }
char f(double);
int main() { return use(1); }
