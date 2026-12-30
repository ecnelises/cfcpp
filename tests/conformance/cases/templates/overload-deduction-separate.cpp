/* cf-test
purpose = "Match the arity before deducing a result and argument separately."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char, int) { return 0; }
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g(f); }
