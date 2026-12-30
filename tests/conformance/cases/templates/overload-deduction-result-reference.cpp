/* cf-test
purpose = "Deduce the return from a fixed const reference signature."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
int f(const int &n) { return n + 1; }
char f(const char &);
template<class R> int g(R (*p)(const int &)) { return p(41); }
int main() { return g(f); }
