/* cf-test
purpose = "Prefer a successful deduction to a conflicting template default."
clauses = ["temp.deduct.type", "temp.param"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T = char> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
