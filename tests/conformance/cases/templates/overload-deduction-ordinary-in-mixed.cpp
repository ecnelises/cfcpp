/* cf-test
purpose = "Prefer a non-template function once another argument supplies the target."
clauses = ["temp.deduct.type", "over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class T> T f(T);
template<class T> int g(T (*p)(T), T x) { return p(x); }
int main() { return g(f, 41); }
