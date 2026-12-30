/* cf-test
purpose = "Deduce the same type from the result and a nested const reference."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
int f(const int &x) { return x + 1; }
char f(int);
template<class T> int g(T (*p)(const T &)) { return p(41); }
int main() { return g(f); }
