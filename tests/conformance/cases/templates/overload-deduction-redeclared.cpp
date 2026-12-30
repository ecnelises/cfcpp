/* cf-test
purpose = "Treat a redeclaration as the same callback."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int);
int f(int n) { return n + 1; }
int f(char n) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
