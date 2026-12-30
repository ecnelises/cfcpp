/* cf-test
purpose = "Deduce a common result and parameter from the only matching signature."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
